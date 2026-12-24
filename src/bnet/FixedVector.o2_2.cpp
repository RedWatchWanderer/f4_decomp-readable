// Functions of bnet/FixedVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <stdlib.h>
#include <stdio.h>

// @f4 0x1425f0b00
namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_ctor {
// src: PC_PDB_2019 0x1425f0b00
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_ctor

// @f4 0x1425f0b80
namespace ns_bnet_impl_FixedVector_ctor_uint64_4 {
// src: PC_PDB_2019 0x1425f0b80
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_uint64(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_uint64(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_uint64_4

// @f4 0x1425f1dc0
namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_dtor {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_dtor

// @f4 0x1425f1e10
namespace ns_bnet_impl_FixedVector_dtor_BNetErrorResult {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_BNetErrorResult(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_BNetErrorResult

// @f4 0x1425f1e60
namespace ns_bnet_impl_FixedVector_dtor_uint64_4 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_uint64_4(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_uint64_4

// @f4 0x1425f45f0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_int_4 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_int_4(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_int_4

// @f4 0x1425f4600
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_int_4_2 {
// Returns the value it is given unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_int_4_2(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_int_4_2

// @f4 0x1425f4610
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_BNetErrorResult_3 {
void* bnet_impl_FixedVector_GetRefDynamicBuffer_BNetErrorResult_3(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_BNetErrorResult_3

// @f4 0x1425f4620
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_BNetErrorResult_3_2 {
void* bnet_impl_FixedVector_GetRefDynamicBuffer_BNetErrorResult_3_2(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_BNetErrorResult_3_2

// @f4 0x1425f4630
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_uint64_4 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_uint64_4(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_uint64_4

// @f4 0x1425f4640
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_uint64_4_2 {
void* bnet_impl_FixedVector_GetRefDynamicBuffer_uint64_4_2(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_uint64_4_2

// @f4 0x1425f4ab0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_4 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_int_4();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_int_4()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_4

// @f4 0x1425f4ac0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BNetErrorResult {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BNetErrorResult();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BNetErrorResult()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BNetErrorResult

// @f4 0x1425f4ad0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_uint64 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_uint64();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_uint64()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_uint64

// @f4 0x14267fbd0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_1000 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { if (dst) *dst = src; }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_1000

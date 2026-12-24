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
#include <winhttp.h>
#include <ctype.h>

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
namespace ns_bnet_impl_FixedVector_ctor_2 {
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

void bnet_impl_FixedVector_operator_assign_3(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_3(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_2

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
namespace ns_bnet_impl_FixedVector_dtor_5 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_5(ArrayBuffer* buffer)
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
}   // namespace ns_bnet_impl_FixedVector_dtor_5

// @f4 0x1425f1e60
namespace ns_bnet_impl_FixedVector_dtor_6 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_6(ArrayBuffer* buffer)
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
}   // namespace ns_bnet_impl_FixedVector_dtor_6

// @f4 0x1425f45f0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_7 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_7(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_7

// @f4 0x1425f4600
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_8 {
// Returns the value it is given unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_8(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_8

// @f4 0x1425f4610
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_9 {
void* bnet_impl_FixedVector_GetRefDynamicBuffer_9(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_9

// @f4 0x1425f4620
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_10 {
void* bnet_impl_FixedVector_GetRefDynamicBuffer_10(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_10

// @f4 0x1425f4630
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_11 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_11(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_11

// @f4 0x1425f4640
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_12 {
void* bnet_impl_FixedVector_GetRefDynamicBuffer_12(void* value)
{
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_12

// @f4 0x1425f4ab0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_2 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_2();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_2()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_2

// @f4 0x1425f4ac0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_3 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_3();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_3()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_3

// @f4 0x1425f4ad0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_4 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_4();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_4()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_4

// @f4 0x14267fbd0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_23 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(DynArray* self, size_t count);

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
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_23

// @f4 0x1426b7280
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_46 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(DynArray* self, size_t count);
extern void std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(DynArray* self, size_t count);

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
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_46

// @f4 0x1426b7360
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_47 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(DynArray* self, size_t count);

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
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_47

// @f4 0x1426b7440
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_48 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(DynArray* self, size_t count);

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
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve_u_int64(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_48

// @f4 0x1426cacd0
namespace ns_bnet_impl_FixedVector_dtor_48 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_FixedVector_dtor_42(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_48

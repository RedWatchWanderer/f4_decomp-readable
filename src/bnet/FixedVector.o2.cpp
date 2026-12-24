// Functions of bnet/FixedVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <new>
#include <utility>
#include <stdarg.h>
#include <type_traits>
#include <cstdarg>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <cstdint>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <stdexcept>
#include <xmemory>

// @f4 0x1426afeb0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_37 {
struct _1426afeb0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_8(_1426afeb0_Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_9(_1426afeb0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426afeb0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_8(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_9(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_9(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_37

// @f4 0x1426affa0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_38 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x88];
};

struct DynArray;
extern void std_vector_Reallocate_12(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x199999999999999ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_12(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_38

// @f4 0x1426b0080
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_39 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem { uint64_t v[2]; };

struct DynArray;
extern void std_vector_Reallocate_10(DynArray* self, size_t count);
extern void std_vector_Reserve_11(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { new (dst) Elem(src); }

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
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_10(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve_11(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve_11(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_39

// @f4 0x1426b0180
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_40 {
// A 0x710-byte record.
struct LargeRecord
{
    uint8_t recordData[0x710];
};

// Owner of a record vector and a fixed block of records filled into it.
struct RecordSet
{
    std::vector<LargeRecord> records;  // 0x00
    uint64_t count;                    // 0x18
    LargeRecord pending[1];            // 0x20, count entries
};

void std_vector_Reallocate_23(std::vector<LargeRecord>* records, size_t capacity);
void std_vector_push_back_bnet_VCCS_Price(RecordSet* set, LargeRecord* record);
void bnet_impl_FixedVector_ClearStaticBuffer_9(RecordSet* set);

// Reserves room for capacity records, adds every pending record, then finishes the set.
void bnet_impl_FixedVector_CopyStaticToDynamic_32(RecordSet* set, size_t capacity)
{
    if (set->records.capacity() < capacity)
    {
        if (set->records.max_size() < capacity)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_23(&set->records, capacity);
    }
    for (uint64_t i = 0; i < set->count; ++i)
        std_vector_push_back_bnet_VCCS_Price(set, &set->pending[i]);
    bnet_impl_FixedVector_ClearStaticBuffer_9(set);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_40

// @f4 0x1426b0230
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_41 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x30];
};

struct DynArray;
extern void std_vector_Reallocate_24(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_UgcAuthor(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x38e38e38e38e38eULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_24(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_UgcAuthor(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_41

// @f4 0x1426b0310
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_42 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x4a0];
};

struct DynArray;
extern void std_vector_Reallocate_25(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_UgcComment(DynArray* self, const Elem& val);
extern void bnet_UgcComment_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3759f22983759fULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_25(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_UgcComment(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_UgcComment_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_42

// @f4 0x1426b03f0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_43 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0xbfe0];
};

struct DynArray;
extern void std_vector_Reallocate_26(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_UgcContent(DynArray* self, const Elem& val);
extern void bnet_UgcContent_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x1558e42606566ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_26(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_UgcContent(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_UgcContent_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_43

// @f4 0x1426b04d0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_44 {
struct StagedRecord
{
    uint8_t recordData[512];
};

struct StagedRecordVector
{
    StagedRecord* first;
    StagedRecord* last;
    StagedRecord* limit;
    size_t stagedCount;

    StagedRecord* StagedRecords()
    {
        return reinterpret_cast<StagedRecord*>(this + 1);
    }

    void bnet_impl_FixedVector_CopyStaticToDynamic_33(size_t capacity);
};

void std_vector_Reallocate_27(StagedRecordVector* records, size_t capacity);
void std_vector_push_back_bnet_UgcNotification(StagedRecordVector* records, const StagedRecord& record);
void bnet_UgcNotification_dtor(StagedRecord* record);

void StagedRecordVector::bnet_impl_FixedVector_CopyStaticToDynamic_33(size_t capacity)
{
    if (static_cast<size_t>(limit - first) < capacity)
    {
        if (capacity > size_t(-1) / sizeof(StagedRecord))
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_27(this, capacity);
    }

    for (size_t index = 0; index < stagedCount; ++index)
        std_vector_push_back_bnet_UgcNotification(this, StagedRecords()[index]);

    for (size_t index = 0; index < stagedCount; ++index)
        bnet_UgcNotification_dtor(&StagedRecords()[index]);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_44

// @f4 0x1426b0590
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_45 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x330];
};

struct DynArray;
extern void std_vector_Reallocate_28(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_UgcReleaseNote(DynArray* self, const Elem& val);
extern void bnet_UgcReleaseNote_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x50505050505050ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_28(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_UgcReleaseNote(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_UgcReleaseNote_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_45

// @f4 0x1426b0760
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_67 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_67(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_67

// @f4 0x1426b0770
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_68 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_68(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_68

// @f4 0x1426b0780
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_69 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_69(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_69

// @f4 0x1426b0790
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_70 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_70(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_70

// @f4 0x1426b07a0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_71 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_71(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_71

// @f4 0x1426b07b0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_72 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_72(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_72

// @f4 0x1426b07c0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_73 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_73(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_73

// @f4 0x1426b07d0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_74 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_74(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_74

// @f4 0x1426b07e0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_75 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_75(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_75

// @f4 0x1426b07f0
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_76 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_76(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_76

// @f4 0x1426b0800
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_77 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_77(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_77

// @f4 0x1426b0810
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_78 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_78(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_78

// @f4 0x1426b09f0
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_24 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_24()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_24

// @f4 0x1426b0a00
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_25 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_25()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_25

// @f4 0x1426b0a10
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_26 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_26()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_26

// @f4 0x1426b0a20
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_27 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_27()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_27

// @f4 0x1426b0a30
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_28 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_28()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_28

// @f4 0x1426b0a40
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_29 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_29()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_29

// @f4 0x1426b0a50
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_30 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_30()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_30

// @f4 0x1426b0a60
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_31 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_31()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_31

// @f4 0x1426b0a70
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_32 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_32()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_32

// @f4 0x1426b0a80
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_33 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_33()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_33

// @f4 0x1426b0a90
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_34 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_34()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_34

// @f4 0x1426b0aa0
namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_35 {
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_35()
{
    return true;
}
}   // namespace ns_bnet_impl_FixedVector_IsOverflowEnabled_35

// @f4 0x1426b0ac0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_29 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_29();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_29()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_29

// @f4 0x1426b0ad0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_30 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_30();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_30()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_30

// @f4 0x1426b0ae0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_31 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_31();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_31()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_31

// @f4 0x1426b0af0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_32 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_32();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_32()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_32

// @f4 0x1426b0b00
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_33 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_33();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_33()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_33

// @f4 0x1426b0b10
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_34 {
class TESForm {
public:
    bool IsInitialized();

    void* vtable;
    void* unk08;
};

bool TESForm::IsInitialized()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_34

// @f4 0x1426b0b20
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_2 {
// Returns the record unchanged; no field is read.
void* bnet_impl_FixedVector_MoveDynamicBuffer_2(void* self)
{
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_2

// @f4 0x1426b0b30
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_3 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_3(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_3

// @f4 0x1426b0b40
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_4 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_4(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_4

// @f4 0x1426b0b50
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_5 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_5(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_5

// @f4 0x1426b0b60
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_6 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_6(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_6

// @f4 0x1426b0b70
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_7 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_7(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_7

// @f4 0x1426b0b80
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_8 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_8(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_8

// @f4 0x1426b0b90
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_9 {
// Returns the record unchanged; no field is read.
void* bnet_impl_FixedVector_MoveDynamicBuffer_9(void* self)
{
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_9

// @f4 0x1426b0ba0
namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_10 {
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_10(void* object)
{
    return object;
}
}   // namespace ns_bnet_impl_FixedVector_MoveDynamicBuffer_10

// @f4 0x1426b0d10
namespace ns_bnet_impl_FixedVector_StaticBuffer_41 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_41(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_41

// @f4 0x1426b0d20
namespace ns_bnet_impl_FixedVector_StaticBuffer_42 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_42(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_42

// @f4 0x1426b0d30
namespace ns_bnet_impl_FixedVector_StaticBuffer_43 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_43(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_43

// @f4 0x1426b0d40
namespace ns_bnet_impl_FixedVector_StaticBuffer_44 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_44(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_44

// @f4 0x1426b0d50
namespace ns_bnet_impl_FixedVector_StaticBuffer_45 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_45(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_45

// @f4 0x1426b0d60
namespace ns_bnet_impl_FixedVector_StaticBuffer_46 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_46(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_46

// @f4 0x1426b0d70
namespace ns_bnet_impl_FixedVector_StaticBuffer_47 {
uintptr_t bnet_impl_FixedVector_StaticBuffer_47(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_47

// @f4 0x1426b0d80
namespace ns_bnet_impl_FixedVector_StaticBuffer_48 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_48(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_48

// @f4 0x1426b0d90
namespace ns_bnet_impl_FixedVector_StaticBuffer_49 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_49(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_49

// @f4 0x1426b0da0
namespace ns_bnet_impl_FixedVector_StaticBuffer_50 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_50(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_50

// @f4 0x1426b0db0
namespace ns_bnet_impl_FixedVector_StaticBuffer_51 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_51(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4a0; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_51

// @f4 0x1426b2420
namespace ns_bnet_impl_FixedVector_back_2 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride710(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x710;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x710 + base;
    }
    return offset - 0x6f0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_2

// @f4 0x1426b2450
namespace ns_bnet_impl_FixedVector_back_3 {
struct bnet_impl_FixedVector_back_3_Element
{
    uint8_t data[0x48];
};

// Reasoned: small-buffer array: the last element, in the heap storage or the inline storage (0x28).
struct bnet_impl_FixedVector_back_3_Array
{
    bnet_impl_FixedVector_back_3_Element* bnet_impl_FixedVector_back_3();

    bnet_impl_FixedVector_back_3_Element* begin; // 0x00
    bnet_impl_FixedVector_back_3_Element* end;   // 0x08
    uint64_t               unk10;
    uint64_t               count; // 0x18
    bnet_impl_FixedVector_back_3_Element  local[1]; // 0x20
};

bnet_impl_FixedVector_back_3_Element* bnet_impl_FixedVector_back_3_Array::bnet_impl_FixedVector_back_3()
{
    if (begin != end)
        return &begin[count - 1];
    return &local[count - 1];
}
}   // namespace ns_bnet_impl_FixedVector_back_3

// @f4 0x1426b2480
namespace ns_bnet_impl_FixedVector_back_4 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4A0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4a0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4a0 + base;
    }
    return offset - 0x480 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_4

// @f4 0x1426b24b0
namespace ns_bnet_impl_FixedVector_back_5 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStrideBFE0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0xbfe0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0xbfe0 + base;
    }
    return offset - 0xbfc0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_5

// @f4 0x1426b24e0
namespace ns_bnet_impl_FixedVector_back_6 {
struct Entry {
    char data[0x200];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The last element: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_back_6(Object* object)
{
    size_t count = object->count;
    Entry* begin = object->begin;
    if (begin != object->end) {
        return &begin[count - 1];
    }
    return &object->inlineData[count - 1];
}
}   // namespace ns_bnet_impl_FixedVector_back_6

// @f4 0x1426b2510
namespace ns_bnet_impl_FixedVector_back_7 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride330(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x330;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x330 + base;
    }
    return offset - 0x310 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_7

// @f4 0x1426b25d0
namespace ns_bnet_impl_FixedVector_begin_4 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_begin_4(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_begin_4

// @f4 0x1426b25e0
namespace ns_bnet_impl_FixedVector_begin_5 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_begin_5(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_begin_5

// @f4 0x1426b26b0
namespace ns_bnet_impl_FixedVector_capacity_6 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_6() const;
};

// The count from first to third, or 10 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_6() const
{
    return first != second ? third - first : 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_6

// @f4 0x1426b26d0
namespace ns_bnet_impl_FixedVector_capacity_7 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_7() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_7() const
{
    return first != second ? third - first : 16;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_7

// @f4 0x1426b26f0
namespace ns_bnet_impl_FixedVector_capacity_8 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_8() const;
};

// The count from first to third, or 20 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_8() const
{
    return first != second ? third - first : 20;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_8

// @f4 0x1426b2710
namespace ns_bnet_impl_FixedVector_capacity_9 {
struct Range
{
    int64_t* first;     // 0x00
    int64_t* last;      // 0x08
    int64_t* cursor;    // 0x10

    int64_t bnet_impl_FixedVector_capacity_9();
};

int64_t Range::bnet_impl_FixedVector_capacity_9()
{
    if (first != last)
        return cursor - first;
    return 25;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_9

// @f4 0x1426b2730
namespace ns_bnet_impl_FixedVector_capacity_10 {
// A block of 160-byte slots: the current pointer sits at 0x10.  src: reasoned name
struct SlotBlock
{
    char* m_pBegin;    // 0x00
    char* m_pEnd;      // 0x08
    char* m_pCurrent;  // 0x10
};

// src: reasoned name — the slot count, with the small-buffer size for an empty block.
size_t SlotBlock_GetCount(const SlotBlock* block)
{
    if (block->m_pBegin != block->m_pEnd)
        return (size_t)((block->m_pCurrent - block->m_pBegin) / 160);

    return 16;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_10

// @f4 0x1426b2770
namespace ns_bnet_impl_FixedVector_capacity_11 {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_10(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_11

// @f4 0x1426b2790
namespace ns_bnet_impl_FixedVector_capacity_12 {
struct Entry {
    char data[0x710];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 8 when the array is empty.
size_t bnet_impl_FixedVector_capacity_11(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_12

// @f4 0x1426b27d0
namespace ns_bnet_impl_FixedVector_capacity_13 {
struct Entry {
    char data[0x48];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 20 when the array is empty.
size_t bnet_impl_FixedVector_capacity_12(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 20;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_13

// @f4 0x1426b2810
namespace ns_bnet_impl_FixedVector_capacity_14 {
struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

int64_t bnet_impl_FixedVector_capacity_13(Buffer* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end) {
        int64_t count = object->capacity - begin;
        return count / 1184;
    }
    return 0x14;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_14

// @f4 0x1426b2850
namespace ns_bnet_impl_FixedVector_capacity_15 {
struct Element
{
    char data[49120];
};

struct Vector
{
    Element* first;       // 0x00
    Element* last;        // 0x08
    Element* end;         // 0x10

    int64_t bnet_impl_FixedVector_capacity_14();
};

int64_t Vector::bnet_impl_FixedVector_capacity_14()
{
    if (first != last)
        return end - first;
    return 25;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_15

// @f4 0x1426b2890
namespace ns_bnet_impl_FixedVector_capacity_16 {
struct Entry {
    char data[0x200];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 20 when the array is empty.
size_t bnet_impl_FixedVector_capacity_15(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 20;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_16

// @f4 0x1426b28b0
namespace ns_bnet_impl_FixedVector_capacity_17 {
struct Entry {
    char data[0x330];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_16(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_17

// @f4 0x1426b2a50
namespace ns_bnet_impl_FixedVector_cbegin_2 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_2(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_2

// @f4 0x1426b2a60
namespace ns_bnet_impl_FixedVector_cbegin_3 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_3(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_3

// @f4 0x1426b2a70
namespace ns_bnet_impl_FixedVector_cbegin_4 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_4(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_4

// @f4 0x1426b2a80
namespace ns_bnet_impl_FixedVector_cbegin_5 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_5(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_5

// @f4 0x1426b2a90
namespace ns_bnet_impl_FixedVector_cbegin_6 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_6(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_6

// @f4 0x1426b2aa0
namespace ns_bnet_impl_FixedVector_cend_2 {
struct Object {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** bnet_impl_FixedVector_cend_2(Object* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_2

// @f4 0x1426b2ac0
namespace ns_bnet_impl_FixedVector_cend_3 {
struct Object {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** bnet_impl_FixedVector_cend_3(Object* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_3

// @f4 0x1426b2ae0
namespace ns_bnet_impl_FixedVector_cend_4 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_cend_4(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_cend_4

// @f4 0x1426b2b00
namespace ns_bnet_impl_FixedVector_cend_5 {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_cend_5(Object* object)
{
    Entry* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_5

// @f4 0x1426b2b30
namespace ns_bnet_impl_FixedVector_cend_6 {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_cend_6(Object* object)
{
    Entry* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_6

// @f4 0x1426b2b60
namespace ns_bnet_impl_FixedVector_clear_26 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_26(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_26

// @f4 0x1426b2b80
namespace ns_bnet_impl_FixedVector_clear_27 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_27(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_27

// @f4 0x1426b2ba0
namespace ns_bnet_impl_FixedVector_clear_28 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_28(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_28

// @f4 0x1426b2bc0
namespace ns_bnet_impl_FixedVector_clear_29 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_29(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_29

// @f4 0x1426b2be0
namespace ns_bnet_impl_FixedVector_clear_30 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_30(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_30

// @f4 0x1426b2f40
namespace ns_bnet_impl_FixedVector_end_4 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_end_4(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_end_4

// @f4 0x1426b3660
namespace ns_bnet_impl_FixedVector_push_back_13 {
extern void bnet_impl_FixedVector_CopyStaticToDynamic_27(void* self, uint64_t newCap);
extern void std_vector_push_back_bnet_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_13(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
            bnet_impl_FixedVector_CopyStaticToDynamic_27(self, nextCount);
            std_vector_push_back_bnet_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_bnet_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_13

// @f4 0x1426b36e0
namespace ns_bnet_impl_FixedVector_push_back_14 {
extern void bnet_impl_FixedVector_CopyStaticToDynamic_28(void* self, uint64_t newCap);
extern void std_vector_push_back_bnet_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_14(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_28(self, nextCount);
            std_vector_push_back_bnet_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_bnet_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_14

// @f4 0x1426b3760
namespace ns_bnet_impl_FixedVector_push_back_15 {
extern void bnet_impl_FixedVector_CopyStaticToDynamic_29(void* self, uint64_t newCap);
extern void std_vector_push_back_bnet_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_15(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x14) {
            bnet_impl_FixedVector_CopyStaticToDynamic_29(self, nextCount);
            std_vector_push_back_bnet_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_bnet_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_15

// @f4 0x1426b37e0
namespace ns_bnet_impl_FixedVector_push_back_16 {
// bnet_impl_FixedVector_push_back_16: push_back on a vector with 25 inline slots. While the heap vector is unused, the
// value goes into the inline slots; when they run out, the contents move to the heap vector,
// which then takes the value and defines the count.

struct InlineVector
{
    void bnet_impl_FixedVector_push_back_16(void* const& a_value);
    void bnet_impl_FixedVector_CopyStaticToDynamic_30(uint64_t a_count);
    void std_vector_push_back_bnet_ElementNode(void* const& a_value);

    void** first;
    void** last;
    void** end;
    uint64_t count;
    void* inlineSlots[25];
};

void InlineVector::bnet_impl_FixedVector_push_back_16(void* const& a_value)
{
    if (first == last) {
        uint64_t newCount = count + 1;
        if (newCount > 25) {
            bnet_impl_FixedVector_CopyStaticToDynamic_30(newCount);
            std_vector_push_back_bnet_ElementNode(a_value);
        } else {
            new (&inlineSlots[newCount - 1]) void*(a_value);
            ++count;
            return;
        }
    } else {
        std_vector_push_back_bnet_ElementNode(a_value);
    }
    count = last - first;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_16

// @f4 0x1426b3860
namespace ns_bnet_impl_FixedVector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<128,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426b3920
namespace ns_bnet_impl_FixedVector_push_back_17 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back_12(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void bnet_impl_FixedVector_CopyStaticToDynamic_31(size_t needed);
    void bnet_impl_FixedVector_push_back_17(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector::bnet_impl_FixedVector_push_back_17(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_31(needed);
            std_vector_push_back_12(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back_12(this, item);
        count = end - begin;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_17

// @f4 0x1426b39a0
namespace ns_bnet_impl_FixedVector_push_back_bnet_VCCS_Price {
struct Item {
    unsigned __int64 storage[226];
    Item(const Item& source);
};
void bnet_VCCS_Price_ctor_bnet_VCCS_Price(Item*, const Item*);
inline Item::Item(const Item& source) { bnet_VCCS_Price_ctor_bnet_VCCS_Price(this,&source); }
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlinePriceVector {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_32(size_t capacity);
    void push_back(const Element& item);
private:
    bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[8];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlinePriceVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            bnet_impl_FixedVector_CopyStaticToDynamic_32(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_VCCS_Price

// @f4 0x1426b3a60
namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcAuthor {
struct FixedString_1426a90a0 {
    char* first;
    char* last;
    char* limit;
    size_t size;
    char local[40];
    FixedString_1426a90a0(FixedString_1426a90a0&& source);
};
typedef FixedString_1426a90a0 Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_bnet_UgcAuthor(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_bnet_UgcAuthor(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_bnet_UgcAuthor(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcAuthor

// @f4 0x1426b3b20
namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcComment {
struct DynArrayItem;

// Copy-constructs an item (0x4a0 bytes) in place.
void bnet_UgcComment_ctor_bnet_UgcComment(DynArrayItem* item, const DynArrayItem& other);

// Item kept by the array: 0x4a0 bytes with a user copy constructor.
struct DynArrayItem
{
    DynArrayItem(const DynArrayItem& other) { bnet_UgcComment_ctor_bnet_UgcComment(this, other); }

    char data[0x4a0];    // contents not used here
};

// Appends to the heap vector (std::vector<item>::push_back).
void std_vector_push_back_bnet_UgcComment(void* vector, const DynArrayItem& item);

// Small-buffer array: up to 20 items live inline; past that they move to a heap vector.
class DynArray
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);
    void PushBack(const DynArrayItem& item);

    DynArrayItem* first;     // 00 heap vector (empty while the items are inline)
    DynArrayItem* last;      // 08
    DynArrayItem* end;       // 10
    unsigned __int64 count;            // 18
    DynArrayItem local[20];  // 20
};

// Adds one item: to the heap vector when already migrated, migrating first when the inline buffer is full.
void DynArray::PushBack(const DynArrayItem& item)
{
    if (first != last) {
        std_vector_push_back_bnet_UgcComment(this, item);
        count = last - first;
    } else {
        unsigned __int64 newCount = count + 1;
        if (newCount > 20) {
            MigrateToDynamic(newCount);
            std_vector_push_back_bnet_UgcComment(this, item);
            count = last - first;
        } else {
            DynArrayItem* slot = &local[newCount - 1];
            new (slot) DynArrayItem(item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcComment

// @f4 0x1426b3be0
namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcContent {
struct Item {
    unsigned __int64 storage[6140];
    void bnet_UgcContent_ctor_bnet_UgcContent(const Item& source);
    Item(const Item& source) { bnet_UgcContent_ctor_bnet_UgcContent(source); }
};
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[25];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 25) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcContent

// @f4 0x1426b3ca0
namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcNotification {
struct Entry {
    unsigned long long storage[64];
    void bnet_UgcNotification_ctor(Entry& source);
    Entry(Entry&& source) { bnet_UgcNotification_ctor(source); }
};
static_assert(sizeof(Entry) == 512, "record stride");
typedef Entry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicEntries {
public:
    void std_vector_push_back_bnet_UgcNotification(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineEntries {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_33(size_t capacity);
    void bnet_impl_FixedVector_push_back_bnet_UgcNotification(Element&& item);
private:
    DynamicEntries dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineEntries::bnet_impl_FixedVector_push_back_bnet_UgcNotification(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_bnet_UgcNotification(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            bnet_impl_FixedVector_CopyStaticToDynamic_33(required);
            dynamic.std_vector_push_back_bnet_UgcNotification(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcNotification

// @f4 0x1426b3d30
namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcReleaseNote {
struct Item {
    unsigned __int64 storage[102];
    void bnet_UgcReleaseNote_ctor(const Item& source);
    Item(const Item& source) { bnet_UgcReleaseNote_ctor(source); }
};
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_UgcReleaseNote

// @f4 0x1426b4360
namespace ns_bnet_impl_FixedVector_reserve_12 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_8(Vector* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_8(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (10 when empty).
void bnet_impl_FixedVector_reserve_7(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 10;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_12

// @f4 0x1426b43c0
namespace ns_bnet_impl_FixedVector_reserve_13 {
struct _1426b43c0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_8(void* v, size_t n);

struct _1426b43c0_Vec {
    _1426b43c0_Item* first;
    _1426b43c0_Item* last;
    _1426b43c0_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_8(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 16;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426b43c0_Helper {
    // src: reasoned name
    static void EnsureVecCap(_1426b43c0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426b43c0_Helper::EnsureVecCap(_1426b43c0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_13

// @f4 0x1426b4420
namespace ns_bnet_impl_FixedVector_reserve_14 {
extern const char string_117[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Vector-like storage for bnet::ElementNode* (8-byte elements)  // src: reasoned
struct ElementVector
{
    unsigned __int64* first;       // 0x00
    unsigned __int64* last;        // 0x08
    unsigned __int64* capacityEnd; // 0x10
};

// Reallocate the vector to hold at least the requested count  // src: reasoned
extern "C" unsigned __int64 std_vector_Reallocate_8(ElementVector* self, unsigned __int64 count);

// Reserve: ensure capacity >= count, return current capacity  // src: reasoned
unsigned __int64 bnet_impl_FixedVector_reserve_8(ElementVector* self, unsigned __int64 count)
{
    unsigned __int64* first = self->first;
    unsigned __int64 capacity;
    if (first != self->last)
        capacity = (unsigned __int64)(self->capacityEnd - first);
    else
        capacity = 20;

    if (count > capacity)
    {
        capacity = (unsigned __int64)(self->capacityEnd - first);
        if (capacity < count)
        {
            if (count > 0x1FFFFFFFFFFFFFFFULL)
                std::_Xlength_error(string_117);
            return std_vector_Reallocate_8(self, count);
        }
    }
    return capacity;
}
}   // namespace ns_bnet_impl_FixedVector_reserve_14

// @f4 0x1426b4480
namespace ns_bnet_impl_FixedVector_reserve_15 {
struct _1426b4480_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_8(void* v, size_t n);

struct _1426b4480_Vec {
    _1426b4480_Item* first;
    _1426b4480_Item* last;
    _1426b4480_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_8(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 25;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426b4480_Helper {
    // src: reasoned name
    static void EnsureVecCap(_1426b4480_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426b4480_Helper::EnsureVecCap(_1426b4480_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_15

// @f4 0x1426b44e0
namespace ns_bnet_impl_FixedVector_reserve_16 {
// bnet_impl_FixedVector_reserve_9: checks whether a 16-byte-element vector can hold a requested element count,
// growing it through the allocation helper when the capacity is insufficient.

extern "C" void std_vector_Reallocate_10(void* array, size_t count);

namespace std
{
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct ElementVector
{
    void* first;
    void* last;
    void* storageEnd;
};

void bnet_impl_FixedVector_reserve_9(ElementVector* array, size_t count)
{
    size_t available;
    if (array->first != array->last)
        available = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    else
        available = 10;

    if (count <= available)
        return;

    size_t capacity = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    if (capacity >= count)
        return;

    if (count > 0x0FFFFFFFFFFFFFFFULL)
        std::_Xlength_error("vector<T> too long");

    std_vector_Reallocate_10(array, count);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_16

// @f4 0x1426b4540
namespace ns_bnet_impl_FixedVector_reserve_17 {
struct Element {
    char data[0x710];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_reserve_34(Vector* vector, size_t count);

// Grows the vector (std_vector_reserve_34) when count exceeds its capacity (8 when empty).
void bnet_impl_FixedVector_reserve_10(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        std_vector_reserve_34(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_17

// @f4 0x1426b4590
namespace ns_bnet_impl_FixedVector_reserve_18 {
// One record of the growable contiguous buffer: 72 bytes.
struct ScrapRecord {
    uint8_t bytes[72];
};

// A growable contiguous buffer of records: the first live record, the end of
// the live range, and the end of the allocated block.
struct RecordBuffer {
    ScrapRecord* begin;
    ScrapRecord* end;
    ScrapRecord* capacity;
};

const int32_t kInitialRecordCount = 20;

void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(RecordBuffer* buffer, size_t count);

// Makes sure the buffer can hold at least count records. A buffer whose live
// range is still empty is treated as already holding room for the initial
// record count, so it is only grown from that point on.
void bnet_impl_FixedVector_reserve_11(RecordBuffer* buffer, size_t count)
{
    size_t room;
    if (buffer->begin != buffer->end) {
        room = (size_t)(buffer->capacity - buffer->begin);
    } else {
        room = kInitialRecordCount;
    }
    if (count > room)
        std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(buffer, count);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_18

// @f4 0x1426b45e0
namespace ns_bnet_impl_FixedVector_reserve_19 {
struct Element {
    char data[0x4a0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_reserve_35(Vector* vector, size_t count);

// Grows the vector (std_vector_reserve_35) when count exceeds its capacity (20 when empty).
void bnet_impl_FixedVector_reserve_12(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        std_vector_reserve_35(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_19

// @f4 0x1426b4630
namespace ns_bnet_impl_FixedVector_reserve_20 {
struct Element {
    char data[0xbfe0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_reserve_36(Vector* vector, size_t count);

// Grows the vector (std_vector_reserve_36) when count exceeds its capacity (25 when empty).
void bnet_impl_FixedVector_reserve_13(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 25;
    if (count > capacity) {
        std_vector_reserve_36(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_20

// @f4 0x1426b4680
namespace ns_bnet_impl_FixedVector_reserve_21 {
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

// Reserves room for count 0x200-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_27(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (20 when empty).
void bnet_impl_FixedVector_reserve_14(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_21

// @f4 0x1426b6b40
namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_dtor {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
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
}   // namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426b6b90
namespace ns_bnet_impl_FixedVector_dtor_46 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Buffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t position;
};

void bnet_impl_FixedVector_dtor_40(Buffer* buffer)
{
    if (buffer->begin != buffer->end)
        buffer->end = buffer->begin;
    buffer->position = 0;
    if (buffer->begin)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_46

// @f4 0x1426b6be0
namespace ns_bnet_impl_FixedVector_dtor_47 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_41(ArrayBuffer* buffer)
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
}   // namespace ns_bnet_impl_FixedVector_dtor_47

// @f4 0x1426b9140
namespace ns_bnet_impl_FixedVector_push_back_18 {
// A growable character buffer: two pointers bound the active range, a count
// tracks the number of stored characters, and short content lives inline.
struct CharBuffer {
    char* begin;         // 0x00
    char* end;           // 0x08
    uint64_t reserved;   // 0x10
    uint64_t count;      // 0x18
    char storage[0xFA0]; // 0x20
};

extern "C" {
void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(CharBuffer* buffer, const char* text);
void bnet_impl_FixedVector_CopyStaticToDynamic_35(CharBuffer* buffer, uint64_t count);
}

// Appends one character to a buffer, growing it when the inline capacity is
// exceeded.  bnet_impl_FixedVector_push_back_18
void bnet_impl_FixedVector_push_back_18(CharBuffer* buffer, const char* text)
{
    if (buffer->begin != buffer->end) {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(buffer, text);
        buffer->count = (uint64_t)(buffer->end - buffer->begin);
        return;
    }
    uint64_t need = buffer->count + 1;
    if (need > 0xFA0) {
        bnet_impl_FixedVector_CopyStaticToDynamic_35(buffer, need);
    } else {
        char* slot = (char*)buffer + need + 0x1f;
        if (slot != nullptr) {
            *slot = *text;
        }
        ++buffer->count;
        return;
    }
    std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(buffer, text);
    buffer->count = (uint64_t)(buffer->end - buffer->begin);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_18

// @f4 0x1426b91b0
namespace ns_bnet_impl_FixedVector_push_back_19 {
extern void bnet_impl_FixedVector_CopyStaticToDynamic_8(void* self, uint64_t newCap);
extern void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_19(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            bnet_impl_FixedVector_CopyStaticToDynamic_8(self, nextCount);
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_19

// @f4 0x1426b9400
namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize {
namespace bnet { namespace _impl {
    template <class T> class StdAllocator {};
} }

namespace std {
    template <class T, class A>
    class vector
    {
    public:
        void resize(size_t newSize);
        T* first;
        T* last;
        T* end;
    };
}

class DynArray_1426b7280 : public std::vector<char, bnet::_impl::StdAllocator<char> >
{
public:
    void MigrateToDynamic(size_t newSize);
    size_t size;                // 0x18
    char inlineData[0xfa0];     // 0x20
};

void bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize(DynArray_1426b7280* self, size_t newSize)
{
    if (self->first == self->last)
    {
        size_t oldSize = self->size;
        if (newSize > oldSize)
        {
            if (newSize > 0xfa0)
            {
                self->MigrateToDynamic(newSize);
                self->resize(newSize);
                self->size = self->last - self->first;
            }
            else
            {
                for (size_t i = oldSize; i < newSize; ++i)
                    ::new (&self->inlineData[i]) char(0);
                self->size = newSize;
            }
        }
        else
            self->size = newSize;
    }
    else
    {
        self->resize(newSize);
        self->size = self->last - self->first;
    }
}
}   // namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize

// @f4 0x1426b94a0
namespace ns_bnet_impl_FixedVector_resize_10 {
struct DynArray_1426b7360
{
    uint8_t* m00;
    uint8_t* m08;
    uint8_t pad10[8];
    uint64_t m18;
    uint8_t data[1];

    void MigrateToDynamic(uint64_t count);
};

void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(DynArray_1426b7360* array, uint64_t count);

// src: RTTI
void bnet_impl_FixedVector_resize_9(DynArray_1426b7360* array, uint64_t count)
{
    if (array->m00 != array->m08)
    {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(array, count);
        array->m18 = (uint64_t)(array->m08 - array->m00);
        return;
    }
    uint64_t size = array->m18;
    if (count > size)
    {
        if (count > 0x1fa0)
        {
            array->MigrateToDynamic(count);
            goto call_path;
        }
        if (size < count)
        {
            uint8_t* fill = array->data + size;
            uint64_t remaining = count - size;
            do
            {
                if (fill)
                    *fill = 0;
                ++fill;
                --remaining;
            } while (remaining != 0);
        }
        array->m18 = count;
        return;
    }
    array->m18 = count;
    return;

call_path:
    std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(array, count);
    array->m18 = (uint64_t)(array->m08 - array->m00);
}
}   // namespace ns_bnet_impl_FixedVector_resize_10

// @f4 0x1426b9540
namespace ns_bnet_impl_FixedVector_resize_11 {
// src: PDB 1.10.155

struct bnet__impl__StdAllocator_uchar
{
};

struct std__vector_uchar
{
    unsigned char *_Myfirst;
    unsigned char *_Mylast;
    unsigned char *_Myend;
};

struct bnet__impl__FixedVector_uchar_4000 : std__vector_uchar
{
    unsigned __int64 m_size;
    unsigned char m_buffer[4000];
};

void bnet_impl_FixedVector_CopyStaticToDynamic_35(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize);
void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(std__vector_uchar *vec, unsigned __int64 newSize);

unsigned char *bnet_impl_FixedVector_resize_10(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize)
{
    unsigned char *result = vec->_Mylast;
    if (vec->_Myfirst != result)
    {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(vec, newSize);
        unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
        vec->m_size = count;
        return (unsigned char *)count;
    }
    unsigned __int64 mSize = vec->m_size;
    if (newSize > mSize)
    {
        if (newSize > 0xFA0)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_35(vec, newSize);
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(vec, newSize);
            unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
            vec->m_size = count;
            return (unsigned char *)count;
        }
        unsigned char *p = result;
        if (mSize < newSize)
        {
            p = vec->m_buffer + mSize;
            unsigned __int64 count = newSize - mSize;
            do
            {
                if (p)
                    *p = 0;
                p++;
                count--;
            }
            while (count);
        }
        vec->m_size = newSize;
        return p;
    }
    vec->m_size = newSize;
    return result;
}
}   // namespace ns_bnet_impl_FixedVector_resize_11

// @f4 0x1426cbeb0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_49 {
struct _1426cbeb0_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reallocate(_1426cbeb0_Holder* self, size_t n);
extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(_1426cbeb0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cbeb0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_49

// @f4 0x1426cbfa0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_50 {
struct _1426cbfa0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_8(_1426cbfa0_Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_9(_1426cbfa0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cbfa0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_8(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_9(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_9(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_50

// @f4 0x1426cc090
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_51 {
struct _1426cc090_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(_1426cc090_Holder* self, size_t n);
extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(_1426cc090_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cc090_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_51

// @f4 0x1426cc300
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + (rax - 1) * 4);
    }

    return (uintptr_t)self + (rax + 7) * 4;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back

// @f4 0x1426cc330
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity {
// A contiguous buffer described by its live range and its allocation.
typedef struct {
    char* begin;
    char* end;
    char* allocationEnd;
} ArrayBuffer;

// bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity
// Returns the element capacity of the buffer; an empty buffer reports a minimum of eight.
ptrdiff_t bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity(ArrayBuffer* buffer)
{
    if (buffer->begin != buffer->end)
        return (buffer->allocationEnd - buffer->begin) >> 2;
    return 8;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity

// @f4 0x1426cc350
namespace ns_bnet_impl_FixedVector_capacity_18 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_17() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_17() const
{
    return first != second ? third - first : 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_18

// @f4 0x1426cc370
namespace ns_bnet_impl_FixedVector_capacity_19 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t bnet_impl_FixedVector_capacity_18() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_18() const
{
    return first != second ? third - first : 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_19

// @f4 0x1426cc390
namespace ns_bnet_impl_FixedVector_cbegin_7 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_7(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_7

// @f4 0x1426cc3a0
namespace ns_bnet_impl_FixedVector_cend_7 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_cend_7(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_cend_7

// @f4 0x1426cc3c0
namespace ns_bnet_impl_FixedVector_clear_31 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_31(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_31

// @f4 0x1426cc400
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back {
// A uint32 vector with room for eight values inline.
struct SmallIndexVector;
void std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(SmallIndexVector* vector, uint64_t extra);

struct SmallIndexVector {
    uint32_t* bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back();

    uint32_t* PushHeap() {
        if (end == capacityEnd) {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
        }
        new (end) uint32_t(0);
        ++end;
        count = end - begin;
        return end - 1;
    }

    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
    uint64_t count;
    uint32_t inlineData[8];
};

void std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(SmallIndexVector* vector, uint64_t extra);
void bnet_impl_FixedVector_CopyStaticToDynamic_36(SmallIndexVector* vector, uint64_t needed);

// Appends a zero and returns it.
uint32_t* SmallIndexVector::bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back() {
    if (begin != end) {
        return PushHeap();
    }
    uint64_t needed = count + 1;
    if (needed > 8) {
        bnet_impl_FixedVector_CopyStaticToDynamic_36(this, needed);
        return PushHeap();
    }
    uint32_t* value = new (&inlineData[needed - 1]) uint32_t(0);
    ++count;
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back

// @f4 0x1426cc4f0
namespace ns_bnet_impl_FixedVector_push_back_20 {
extern void bnet_impl_FixedVector_CopyStaticToDynamic_37(void* self, uint64_t newCap);
extern void std_vector_push_back_bnet_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_20(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x8) {
            bnet_impl_FixedVector_CopyStaticToDynamic_37(self, nextCount);
            std_vector_push_back_bnet_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_bnet_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_20

// @f4 0x1426cc570
namespace ns_bnet_impl_FixedVector_push_back_bnet_Platform {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_38(void* self, uint64_t count);
extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(void* self, void* value);

struct Cls {
    uint32_t* begin;
    uint32_t* end;
    uint8_t unk10[8];
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" void bnet_impl_FixedVector_push_back_bnet_Platform(Cls* self, uint32_t* value)
{
    uint32_t* rax = self->end;
    if (self->begin != rax) {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 8U) {
            bnet_impl_FixedVector_CopyStaticToDynamic_38(self, count);
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(self, value);
        } else {
            uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c) + count;
            if (slot != nullptr) {
                *slot = *value;
            }
            ++self->unk18;
            return;
        }
    }
    int64_t diff = reinterpret_cast<int64_t>(self->end) - reinterpret_cast<int64_t>(self->begin);
    self->unk18 = static_cast<uint64_t>(diff >> 2);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_Platform

// @f4 0x1426cc5f0
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(Vector* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (8 when empty).
void bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_reserve(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_reserve

// @f4 0x1426cc650
namespace ns_bnet_impl_FixedVector_reserve_22 {
struct _1426cc650_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_8(void* v, size_t n);

struct _1426cc650_Vec {
    _1426cc650_Item* first;
    _1426cc650_Item* last;
    _1426cc650_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_8(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 8;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426cc650_Helper {
    // src: reasoned name
    static void EnsureVecCap(_1426cc650_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426cc650_Helper::EnsureVecCap(_1426cc650_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_22

// @f4 0x1426cf3f0
namespace ns_bnet_impl_FixedVector_dtor_49 {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct HeapVector;
void bnet_impl_FixedVector_clear_32(HeapVector* p);

struct Object
{
    ~Object();

    char m_data[0x730];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Object* const end = last;
            for (Object* item = first; item != end; ++item)
            {
                if (item)
                    item->~Object();
            }
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Object* first;
    Object* last;
    Object* limit;
};

// src: reasoned from the byte pattern shared with sibling destructors in
// src/f4staging/f4blk_o2.cpp.
struct DynArray
{
    __forceinline ~DynArray() { bnet_impl_FixedVector_clear_32(&items); }

    HeapVector items;
};

void bnet_impl_FixedVector_dtor_43(DynArray* self)
{
    self->~DynArray();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_49

// @f4 0x1426cf870
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_28 {
struct Element {
    char data[0x730];
};
struct Array {
    char pad00[0x18];
    size_t count;                 // 18
    Element items[1];   // 20
};
void bnet_EntitlementsType_BaseMapping_dtor(Element* element);

// Destroys the count elements of the inline array (bnet_EntitlementsType_BaseMapping_dtor).
void bnet_impl_FixedVector_ClearStaticBuffer_26(Array* array)
{
    for (size_t i = 0; i < array->count; ++i) {
        bnet_EntitlementsType_BaseMapping_dtor(&array->items[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_28

// @f4 0x1426cfb10
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_52 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x730];
};

struct DynArray;
extern void std_vector_Reallocate_29(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_Entitlements_Mapping(DynArray* self, const Elem& val);
extern void bnet_EntitlementsType_BaseMapping_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x239e0d5b450239ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_29(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_Entitlements_Mapping(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_EntitlementsType_BaseMapping_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_52

// @f4 0x1426cfff0
namespace ns_bnet_impl_FixedVector_back_8 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride730(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x730;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x730 + base;
    }
    return offset - 0x710 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_8

// @f4 0x1426d0050
namespace ns_bnet_impl_FixedVector_capacity_20 {
struct Entry {
    char data[0x730];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t bnet_impl_FixedVector_capacity_19(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_20

// @f4 0x1426d00c0
namespace ns_bnet_impl_FixedVector_cbegin_8 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_8(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_8

// @f4 0x1426d00d0
namespace ns_bnet_impl_FixedVector_cend_8 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_cend_8(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_cend_8

// @f4 0x1426d00f0
namespace ns_bnet_impl_FixedVector_clear_32 {
extern "C" void bnet_EntitlementsType_BaseMapping_dtor(void* self);
extern "C" void std_vector_clear_16(void* self);

struct Cls {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20[0x730];
};

extern "C" void bnet_impl_FixedVector_clear_32(Cls* self)
{
    if (self->unk00 == self->unk08) {
        uint64_t i = 0;
        if (self->unk18 > 0) {
            uint8_t* p = self->unk20;
            do {
                bnet_EntitlementsType_BaseMapping_dtor(p);
                ++i;
                p += 0x730;
            } while (i < self->unk18);
            self->unk18 = 0;
            return;
        }
        self->unk18 = 0;
        return;
    }
    std_vector_clear_16(self);
    self->unk18 = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_32

// @f4 0x1426d22d0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_53 {
namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct VectorItem {
    char storage[0x4f8];
};

struct VectorHost {
    char* first;         // 0x00
    char* last;          // 0x08
    char* storageEnd;    // 0x10
    size_t count;        // 0x18
    VectorItem items[1]; // 0x20
};

void std_vector_Reallocate_30(VectorHost* self, size_t requested);
void std_vector_push_back_bnet_VCCS_AssociatedMedia(VectorHost* self, void* item);
void bnet_impl_FixedVector_ClearStaticBuffer_5(VectorHost* self);

void bnet_impl_FixedVector_CopyStaticToDynamic_40(VectorHost* self, size_t requested)
{
    size_t capacity = (size_t)((self->storageEnd - self->first) / (ptrdiff_t)sizeof(VectorItem));
    if (capacity < requested) {
        if (requested > (size_t)-1 / sizeof(VectorItem)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_30(self, requested);
    }
    for (size_t i = 0; i < self->count; ++i) {
        std_vector_push_back_bnet_VCCS_AssociatedMedia(self, &self->items[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_5(self);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_53

// @f4 0x1426d2380
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_54 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// A heap buffer released through the allocator's free function.
struct Buffer {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void Release()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

// 408-byte record: two buffers and other data.
struct Record {
    Buffer first;
    uint8_t pad18[0x30];
    Buffer second;
    uint8_t pad60[0x198 - 0x60];
};

struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
};

struct RecordSet;

void std_vector_Reallocate_31(RecordSet* set, uint64_t count);
void std_vector_push_back_bnet_VCCS_Catalog_LocalizationData_FieldData(RecordSet* set, Record* record);

struct RecordSet {
    RecordVector records;
    uint64_t count;
    Record pending[1];

    void Reserve(uint64_t wanted)
    {
        if ((uint64_t)(records.end - records.first) < wanted) {
            if (0xa0a0a0a0a0a0a0ULL < wanted)
                std::_Xlength_error("vector<T> too long");
            std_vector_Reallocate_31(this, wanted);
        }
    }
};

// Reserves room for the given number of records, moves every pending record into the vector and then releases the
// pending records' buffers.
void bnet_impl_FixedVector_CopyStaticToDynamic_41(RecordSet* set, uint64_t wanted)
{
    set->Reserve(wanted);
    for (uint64_t i = 0; i < set->count; ++i)
        std_vector_push_back_bnet_VCCS_Catalog_LocalizationData_FieldData(set, &set->pending[i]);
    for (uint64_t i = 0; i < set->count; ++i) {
        Record* record = &set->pending[i];
        record->second.Release();
        record->first.Release();
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_54

// @f4 0x1426d2490
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_55 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x298];
};

struct DynArray;
extern void std_vector_Reallocate_32(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_VCCS_Fulfillment_Item(DynArray* self, const Elem& val);
extern void bnet_impl_FixedVector_ClearStaticBuffer_21(DynArray* self);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x62b2e43dafcea6ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_32(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_VCCS_Fulfillment_Item(this, m_inlineBuf[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_21(this);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_55

// @f4 0x1426d2c20
namespace ns_bnet_impl_FixedVector_back_9 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F8(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f8;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f8 + base;
    }
    return offset - 0x4d8 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_9

// @f4 0x1426d2c50
namespace ns_bnet_impl_FixedVector_back_10 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride298(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x298;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x298 + base;
    }
    return offset - 0x278 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_10

// @f4 0x1426d2cb0
namespace ns_bnet_impl_FixedVector_capacity_21 {
struct Range
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* current;
};

uint64_t bnet_impl_FixedVector_capacity_20(Range* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end)
        return (object->current - begin) / 1272;
    return 1;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_21

// @f4 0x1426d2cf0
namespace ns_bnet_impl_FixedVector_capacity_22 {
struct Entry {
    char data[0x198];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 5 when the array is empty.
size_t bnet_impl_FixedVector_capacity_21(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 5;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_22

// @f4 0x1426d2d30
namespace ns_bnet_impl_FixedVector_capacity_23 {
struct Entry {
    char data[0x298];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t bnet_impl_FixedVector_capacity_22(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_23

// @f4 0x1426d2f30
namespace ns_bnet_impl_FixedVector_emplace_back_3 {
struct Object
{
    uint8_t* begin;
    uint8_t* end;
    uint64_t unk10;
    uint64_t count;
};

void std_vector_emplace_back_3(Object* buffer);
void bnet_impl_FixedVector_CopyStaticToDynamic_40(Object* buffer, uint64_t value);
uint8_t* bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia(uint8_t* slot);

uint8_t* bnet_impl_FixedVector_emplace_back_3(Object* buffer)
{
    if (buffer->begin != buffer->end)
    {
        std_vector_emplace_back_3(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    const uint64_t next = buffer->count + 1;
    if (next > 1)
    {
        bnet_impl_FixedVector_CopyStaticToDynamic_40(buffer, next);
        std_vector_emplace_back_3(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    uint8_t* slot = bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia(reinterpret_cast<uint8_t*>(buffer) - 0x4d8 + next * 0x4f8);
    ++buffer->count;
    return slot;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_3

// @f4 0x1426d2fe0
namespace ns_bnet_impl_FixedVector_emplace_back_4 {
struct Cursor {
    Cursor() : data(), field_18(0), flag(0) {}

    std::vector<uint8_t> data;
    void* field_18;
    uint8_t flag;
};

struct Element {
    Element()
    {
        cursor.data.clear();
        limit = 0x7fffffff;
        active = 0;
    }

    void* field_00;
    Cursor cursor;
    uint8_t field_30[0x240];
    int32_t limit;
    uint8_t field_274[0x1c];
    uint8_t active;
    uint8_t field_291[7];
};

struct ElementList {
    Element* begin;
    Element* end;
    void* field_10;
    size_t count;
    Element inlineElements[1];
};

void bnet_impl_FixedVector_CopyStaticToDynamic_42(ElementList* list, size_t capacity);
void std_vector_emplace_back_4(ElementList* list);

// Appends a default-constructed element, using the inline storage while the list is empty and holds nothing yet.
Element* bnet_impl_FixedVector_emplace_back_4(ElementList* list)
{
    if (list->begin != list->end) {
        std_vector_emplace_back_4(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    size_t newCount = list->count + 1;
    if (newCount > 1) {
        bnet_impl_FixedVector_CopyStaticToDynamic_42(list, newCount);
        std_vector_emplace_back_4(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    Element* element = new (&list->inlineElements[newCount - 1]) Element;
    ++list->count;
    return element;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_4

// @f4 0x1426d30c0
namespace ns_bnet_impl_FixedVector_emplace_back_5 {
struct Element {
    uint8_t data[0x710];
};

struct Container {
    uint8_t* begin;
    uint8_t* current;
    uint64_t unk10;
    uint64_t count;
    Element elements[8];
};

void std_vector_emplace_back_5(Container* container);
void bnet_impl_FixedVector_CopyStaticToDynamic_32(Container* container, uint64_t count);
Element* bnet_impl_Memory_PlacementNew_bnet_VCCS_Price(Element* element);

Element* bnet_impl_FixedVector_emplace_back_5(Container* container)
{
    Container* self = container;

    if (self->begin != self->current)
    {
        std_vector_emplace_back_5(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element);
        return reinterpret_cast<Element*>(end) - 1;
    }

    uint64_t next = self->count + 1;
    if (next > 8)
    {
        bnet_impl_FixedVector_CopyStaticToDynamic_32(self, next);
        std_vector_emplace_back_5(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element);
        return reinterpret_cast<Element*>(end) - 1;
    }

    Element* element = bnet_impl_Memory_PlacementNew_bnet_VCCS_Price(&self->elements[next - 1]);
    ++self->count;
    return element;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_5

// @f4 0x1426d3320
namespace ns_bnet_impl_FixedVector_push_back_bnet_VCCS_Catalog_LocalizationData_FieldData {
struct StringPair {
    unsigned __int64 storage[51];
    StringPair(const StringPair& source);
};
struct Item : StringPair {};
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class StringPairVector {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_41(size_t capacity);
    void push_back(const Element& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[5];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void StringPairVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            bnet_impl_FixedVector_CopyStaticToDynamic_41(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_VCCS_Catalog_LocalizationData_FieldData

// @f4 0x1426d69c0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_56 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x4f0];
};

struct DynArray;
extern void std_vector_Reallocate_33(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_MediaImage(DynArray* self, const Elem& val);
extern void bnet_impl_FixedVector_ClearStaticBuffer_6(DynArray* self);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x33d91d2a2067b2ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_33(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_MediaImage(this, m_inlineBuf[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_6(this);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_56

// @f4 0x1426d6a70
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_57 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x160];
};

struct DynArray;
extern void std_vector_Reallocate_34(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_MediaImageFile(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xae4c415c9882b9ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_34(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_MediaImageFile(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_57

// @f4 0x1426d7280
namespace ns_bnet_impl_FixedVector_back_11 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f0 + base;
    }
    return offset - 0x4d0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_11

// @f4 0x1426d72b0
namespace ns_bnet_impl_FixedVector_back_12 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride178(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x178;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x178 + base;
    }
    return offset - 0x158 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_12

// @f4 0x1426d72e0
namespace ns_bnet_impl_FixedVector_back_13 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride1C0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x1c0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x1c0 + base;
    }
    return offset - 0x1a0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace ns_bnet_impl_FixedVector_back_13

// @f4 0x1426d7310
namespace ns_bnet_impl_FixedVector_capacity_24 {
struct Entry {
    char data[0x4f0];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_23(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_24

// @f4 0x1426d7350
namespace ns_bnet_impl_FixedVector_capacity_25 {
struct Entry {
    char data[0x178];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 3 when the array is empty.
size_t bnet_impl_FixedVector_capacity_24(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 3;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_25

// @f4 0x1426d7390
namespace ns_bnet_impl_FixedVector_capacity_26 {
struct Entry {
    char data[0x1c0];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_25(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_26

// @f4 0x1426d7430
namespace ns_bnet_impl_FixedVector_push_back_bnet_MediaImage {
struct Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage
{
    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage(const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage& o) throw();
    char data[0x4f0];
};

struct DynArray
{
    void MigrateToDynamic(uint64_t count) throw();

    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* first;       // 0x00
    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                     // 0x18
    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage inlineData[10];   // 0x20

    void bnet_impl_FixedVector_push_back_bnet_MediaImage(const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* element);
};

void std_vector_push_back_bnet_MediaImage(DynArray* self, const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* element) throw();

void DynArray::bnet_impl_FixedVector_push_back_bnet_MediaImage(const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* element)
{
    if (first != last)
    {
        std_vector_push_back_bnet_MediaImage(this, element);
        count = last - first;
        return;
    }
    uint64_t needed = count + 1;
    if (needed > 10)
    {
        MigrateToDynamic(needed);
        std_vector_push_back_bnet_MediaImage(this, element);
        count = last - first;
    }
    else
    {
        Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* p = &inlineData[needed - 1];
        p->Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage::Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage(*element);
        ++count;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_MediaImage

// @f4 0x1426d74e0
namespace ns_bnet_impl_FixedVector_push_back_bnet_MediaImageFile {
struct Item;
void bnet_MediaImageFile_ctor(Item* slot, const Item& item);

struct Item
{
    uint8_t data[0x178];
    __forceinline Item(const Item& other)
    {
        bnet_MediaImageFile_ctor(this, other);
    }
};

struct Vec
{
    uint8_t* begin;
    uint8_t* end;
    uint64_t unk10;
    uint64_t count;
};

void std_vector_push_back_bnet_MediaImageFile(Vec* vec, const Item& item);
void bnet_impl_FixedVector_CopyStaticToDynamic_43(Vec* vec, uint64_t newCount);

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::MediaImageFile,3,1,bnet::_impl::StdAllocator<bnet::MediaImageFile> >::push_back
void bnet_impl_FixedVector_push_back_bnet_MediaImageFile(Vec* vec, const Item& item)
{
    uint64_t next = static_cast<uint64_t>(-2);

    if (vec->begin != vec->end)
    {
        std_vector_push_back_bnet_MediaImageFile(vec, item);
        next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
    }
    else
    {
        uint64_t newCount = vec->count + 1;
        if (newCount > 3)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_43(vec, newCount);
            std_vector_push_back_bnet_MediaImageFile(vec, item);
            next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
        }
        else
        {
            Item* slot = reinterpret_cast<Item*>(
                reinterpret_cast<uint8_t*>(vec) - 0x158 + newCount * 0x178);
            ::new (static_cast<void*>(slot)) Item(item);
            ++vec->count;
            return;
        }
    }

    vec->count = next;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_MediaImageFile

// @f4 0x1426d75a0
namespace ns_bnet_impl_FixedVector_push_back_bnet_MediaLink {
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


typedef TextEntry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicVector {
public:
    void std_vector_push_back_bnet_MediaLink(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineTextEntries {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_44(size_t capacity);
    void bnet_impl_FixedVector_push_back_bnet_MediaLink(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineTextEntries::bnet_impl_FixedVector_push_back_bnet_MediaLink(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_bnet_MediaLink(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_44(required);
            dynamic.std_vector_push_back_bnet_MediaLink(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_MediaLink

// @f4 0x1426db280
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_59 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x128];
};

struct DynArray;
extern void std_vector_Reallocate_36(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_LegalDocument(DynArray* self, const Elem& val);
extern void bnet_LegalDocument_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xdd67c8a60dd67cULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_36(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_LegalDocument(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_LegalDocument_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_59

// @f4 0x1426dbac0
namespace ns_bnet_impl_FixedVector_push_back_bnet_LegalDocument {
struct Item;
void bnet_LegalDocument_ctor_bnet_LegalDocument(Item* dest, const Item* src);
struct Item {
    unsigned __int64 storage[37];
    Item(const Item& src) {
        bnet_LegalDocument_ctor_bnet_LegalDocument(this, &src);
    }
};
class Vec {
public:
    void push_back(const Item& item);
    Item* first;
    Item* last;
    Item* limit;
};
template<class T> static void ConstructAt(T* dest, const T& item) { new (dest) T(item); }
class DynArray {
public:
    void MigrateToDynamic(size_t required);
    void bnet_impl_FixedVector_push_back_bnet_LegalDocument(const Item& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Item), __alignof(Item)>::type slots[5];
};

void DynArray::bnet_impl_FixedVector_push_back_bnet_LegalDocument(const Item& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Item*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_bnet_LegalDocument

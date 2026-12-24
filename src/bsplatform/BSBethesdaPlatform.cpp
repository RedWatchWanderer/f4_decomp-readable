// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <chrono>
#include "BSSpinLock.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <vector>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142571ec0
namespace ns_BSPlatform_BSBethesdaPlatform_InitSDM {
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    static void InitSDM();
};
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_224[];

// src: PC_PDB_2019 0x142571ec0
void BSPlatform::BSBethesdaPlatform::InitSDM() {
    if (!BSTSingletonSDMBase_pinstanceS_256) {
        void* storage = BSTSingletonSDMOpStaticBuffer_cBuffer_224;
        BSTSingletonSDMBase_pinstanceS_256 = new (storage) BSBethesdaPlatform();
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_InitSDM

// @f4 0x142571f00
namespace ns_BSPlatform_BSBethesdaPlatform_KillSDM {
extern "C" void BSPlatform_BSBethesdaPlatform_Shutdown(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_256;

extern "C" void BSPlatform_BSBethesdaPlatform_KillSDM()
{
    BSPlatform_BSBethesdaPlatform_Shutdown(BSTSingletonSDMBase_pinstanceS_256);
    void* obj = BSTSingletonSDMBase_pinstanceS_256;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*DestroyFunc)(void*, uint32_t);
        DestroyFunc destroy = reinterpret_cast<DestroyFunc>(vtable[0]);
        destroy(obj, 0);
        BSTSingletonSDMBase_pinstanceS_256 = nullptr;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_KillSDM

// @f4 0x142578180
namespace ns_std_Tree_insert_pair_u_int64_BSPlatform_BSAsyncRequestBase {
struct Localm18;
struct Result0;
struct Result1;
struct Arg1;

struct Localm18
{
	char pad00[0x10];
};

struct Member20_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x20];
	Member20_Result0 k20;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned char u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
};

Result0* std_Tree_buy_Buynode_pair_u_int64_BSPlatform_BSAsyncRequestBase(unsigned __int64, unsigned __int64);
Result1* std_Tree_Insert_nohint_BSBethesdaPlatform(unsigned __int64, void*, unsigned int, void*, Result0*);

Arg1* std_Tree_insert_pair_u_int64_BSPlatform_BSAsyncRequestBase(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	Result0* r0 = std_Tree_buy_Buynode_pair_u_int64_BSPlatform_BSAsyncRequestBase(auiArg0, auiArg2);
	Result1* r1 = std_Tree_Insert_nohint_BSBethesdaPlatform(auiArg0, &kLocalm18, 0, &r0->k20, r0);
	unsigned __int64 v0 = r1->u0;
	apArg1->u8 = (unsigned char)r1->u8;
	apArg1->u0 = v0;
	return apArg1;
}
}   // namespace ns_std_Tree_insert_pair_u_int64_BSPlatform_BSAsyncRequestBase

// @f4 0x142578310
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform {
namespace bnet {
namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x142578310
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<BNetErrorResult&&>(other.m_data)),
      m_error(other.m_error),
      m_status(other.m_status)
{
}

}  // namespace bnet
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform

// @f4 0x1425783a0
#pragma push_macro("BNET_ASSERT")
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2 {
extern const char string_2723[];  // assert location text
extern const char string_2722[];  // assert location text

namespace bnet {

// Reports a failed assertion; returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

#define BNET_ASSERT(expr, line) do { const bool bAssertOk = (expr); if (!bAssertOk && bnet_impl_OnAssertFail(#expr, string_2723, string_2722, line)) __debugbreak(); } while (0)

namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult() : m_code(0) {}
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    BNetError() : m_value(0) {}
    BNetError(const BNetError& other) : m_value(other.m_value) {}
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x1425783a0
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    BNET_ASSERT(!m_dataSet, 0x48);
}

}  // namespace bnet
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2
#pragma pop_macro("BNET_ASSERT")

// @f4 0x142578490
namespace ns_bnet_CallbackWrapper_ctor_BSBethesdaPlatform {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform(Object* apThis, Source* apOther);
extern void* bnet_CallbackWrapper_vftable[];

Object* bnet_CallbackWrapper_ctor_BSBethesdaPlatform(Object* apThis, Source* apOther)
{
	bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform(apThis, apOther);
	apThis->pVtable = bnet_CallbackWrapper_vftable;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_BSBethesdaPlatform

// @f4 0x142578510
namespace ns_bnet_CallbackWrapper_ctor_BSBethesdaPlatform_2 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2(Object* apThis, Source* apOther);
extern void* bnet_CallbackWrapper_vftable[];

Object* bnet_CallbackWrapper_ctor_BSBethesdaPlatform_2(Object* apThis, Source* apOther)
{
	bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2(apThis, apOther);
	apThis->pVtable = bnet_CallbackWrapper_vftable;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_BSBethesdaPlatform_2

// @f4 0x142578560
namespace ns_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char {
struct bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char();
};

bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char::bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(this);
}
}   // namespace ns_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_char

// @f4 0x1425785a0
namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform {
// Moves the source's subobject into the destination.  src: traced callee
extern "C" void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(void* out, void* source, uint64_t value);

// The moved-from holder: an offset/token at +0x08 and a subobject at +0x10.
// src: reasoned name
struct Holder {
    uint8_t pad00[8];       // 0x00
    uint64_t field8;        // 0x08
    volatile uint8_t field10; // 0x10
};

// The destination: the same shape.  src: reasoned name
struct Destination {
    uint8_t pad00[8];    // 0x00
    uint64_t field8;     // 0x08
    uint8_t field10;     // 0x10
};

// Transfers the source's subobject into the destination, clearing the source.
// src: reasoned name
Destination* bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform(Destination* out, Holder* source)
{
    out->field8 = 0;
    out->field10 = 0;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(out, (uint8_t*)source + 0x10, source->field8);
    source->field8 = 0;
    source->field10 = 0;
    return out;
}
}   // namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform

// @f4 0x142578610
namespace ns_bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char {
struct bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char();
};

bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char::bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(this);
}
}   // namespace ns_bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_char

// @f4 0x142578660
namespace ns_bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform {
struct bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform();
};

bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform::bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform

// @f4 0x1425786a0
namespace ns_bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2 {
extern "C" void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(void* dst, const char* src, void* ptr);

struct _Base_1425786a0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425786a0 : _Base_1425786a0 {
    char buf[8];

    _MoveObj_1425786a0* MoveConstruct(_MoveObj_1425786a0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3, and clearing source.
// src: reasoned name
_MoveObj_1425786a0* _MoveObj_1425786a0::MoveConstruct(_MoveObj_1425786a0* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2

// @f4 0x142578710
namespace ns_bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_3 {
struct bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2();
};

bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2::bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_BSBethesdaPlatform_3

// @f4 0x142578790
namespace ns_bnet_UniquePtr_ctor_BSBethesdaPlatform {
extern "C" {
    extern const char string_2713[];
    extern const char string_2712[];
    extern const char string_2711[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_BSBethesdaPlatform(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(string_2713, string_2712, string_2711, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_BSBethesdaPlatform

// @f4 0x1425787e0
namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_ctor {
extern "C" {
    extern const char string_2713[];
    extern const char string_2712[];
    extern const char string_2711[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_BSPlatform_BSTerminatedCallback_ctor(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(string_2713, string_2712, string_2711, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_ctor

// @f4 0x142578830
namespace ns_std_Tree_ctor_BSBethesdaPlatform {
void* std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(void*);

void* std_Tree_ctor_BSBethesdaPlatform(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_ctor_BSBethesdaPlatform

// @f4 0x142578860
namespace ns_std_Tree_alloc_ctor_allocator_pair_u_int64_BSPlatform_BSAsyncRequestBase {
void* std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(void*);

void* std_Tree_alloc_ctor_allocator_pair_u_int64_BSPlatform_BSAsyncRequestBase(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_allocator_pair_u_int64_BSPlatform_BSAsyncRequestBase

// @f4 0x142578890
namespace ns_std_Tree_buy_ctor_allocator_pair_u_int64_BSPlatform_BSAsyncRequestBase {
void* std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(void*);

void* std_Tree_buy_ctor_allocator_pair_u_int64_BSPlatform_BSAsyncRequestBase(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_allocator_pair_u_int64_BSPlatform_BSAsyncRequestBase

// @f4 0x1425788c0
namespace ns_std_Tree_comp_ctor_BSBethesdaPlatform {
void* std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(void*);

void* std_Tree_comp_ctor_BSBethesdaPlatform(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_BSBethesdaPlatform

// @f4 0x142578970
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578970 (std::function<void (BSPlatform::BNetResult, unsigned __int64)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64)>;

}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_BSBethesdaPlatform

// @f4 0x1425789c0
namespace ns_std_function_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x1425789c0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)>;

}
}   // namespace ns_std_function_ctor_BSBethesdaPlatform

// @f4 0x142578a60
namespace ns_std_function_ctor_BSBethesdaPlatform_3 {
// src: PC_PDB_2019 0x142578a60 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)>;

}
}   // namespace ns_std_function_ctor_BSBethesdaPlatform_3

// @f4 0x142578ab0
namespace ns_std_function_ctor_BSBethesdaPlatform_4 {
struct FuncBase
{
    virtual FuncBase* _Copy(void* _Where) = 0;
};

struct FuncClass
{
    ~FuncClass();

    char _Space[0x18];                // 0x00
    FuncBase* _Impl;        // 0x18
};

struct Function : FuncClass
{
    Function(Function& _Right);
};

Function::Function(Function& _Right)
{
    FuncBase* pImpl = _Right._Impl;
    if (pImpl == 0)
        _Impl = 0;
    else if (pImpl == (FuncBase*)&_Right)
        _Impl = pImpl->_Copy(&_Space);
    else
        _Impl = pImpl->_Copy(0);
}
}   // namespace ns_std_function_ctor_BSBethesdaPlatform_4

// @f4 0x142578b00
namespace ns_std_function_ctor_BSBethesdaPlatform_5 {
// src: PC_PDB_2019 0x142578b00 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)>;

}
}   // namespace ns_std_function_ctor_BSBethesdaPlatform_5

// @f4 0x142578bf0
namespace ns_std_function_ctor_BSBethesdaPlatform_8 {
// src: PC_PDB_2019 0x142578bf0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)>;

}
}   // namespace ns_std_function_ctor_BSBethesdaPlatform_8

// @f4 0x142578c40
namespace ns_std_function_ctor_BSBethesdaPlatform_9 {
// src: PC_PDB_2019 0x142578c40 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)>;

}
}   // namespace ns_std_function_ctor_BSBethesdaPlatform_9

// @f4 0x142578c90
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578c90 (std::function<void (BSPlatform::BNetResult, unsigned __int64, int)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, int)>;

}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_ctor_BSBethesdaPlatform

// @f4 0x142578ce0
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578ce0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const char *)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const char *)>;

}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_BSBethesdaPlatform

// @f4 0x142578d30
namespace ns_std_map_ctor_BSBethesdaPlatform {
void* std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(void*);

void* std_map_ctor_BSBethesdaPlatform(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_BSBethesdaPlatform(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_map_ctor_BSBethesdaPlatform

// @f4 0x142578d80
namespace ns_bnet_BNetErrorResult_ctor_BSBethesdaPlatform {
struct Owner;

// A short buffer with inline storage.  src: reasoned name
struct Buffer {
    void* data;
    uint64_t size;
    char storage[8];
    void MoveFrom(Buffer* other);
};

void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(Buffer* buffer, const char* text, uint64_t size);

inline void Buffer::MoveFrom(Buffer* other)
{
    size = 0;
    storage[0] = 0;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(this, other->storage, other->size);
    other->size = 0;
    other->storage[0] = 0;
}

// src: reasoned name
struct Object {
    Owner* owner;
    Buffer buffer;
};

// Moves the other object's owner and buffer into this one, leaving the other empty.
Object* bnet_BNetErrorResult_ctor_BSBethesdaPlatform(Object* object, Object* other)
{
    object->owner = other->owner;
    object->buffer.MoveFrom(&other->buffer);
    return object;
}
}   // namespace ns_bnet_BNetErrorResult_ctor_BSBethesdaPlatform

// @f4 0x142578f30
namespace ns_bnet_Product_ctor_char_char_char_char_char {
// Allocation-free string with an inline buffer; the constructor only touches the
// bookkeeping pointer and the first byte of the buffer.
namespace bnet
{
    namespace _impl
    {
        namespace _detail
        {
            template <int N>
            class FixedString
            {
            public:
                void* m_pFirst;
                char* m_pData;
                char m_buf[N];

                void Clear()
                {
                    m_pData = 0;
                    m_buf[0] = 0;
                }
            };
        }
    }

    class Product
    {
    public:
        enum BILoggingPlatform
        {
            kNone = 0
        };

        Product(const char* beamKey, const char* name, const char* version,
                const char* webPurifyKey, const char* gspKey);

    private:
        char m_name[128];
        char m_version[32];
        _impl::_detail::FixedString<256> m_beamKey;
        _impl::_detail::FixedString<33> m_webPurifyKey;
        _impl::_detail::FixedString<256> m_oauthClientId;
        _impl::_detail::FixedString<37> m_applicationId;
        _impl::_detail::FixedString<256> m_notificationsProductId;
        _impl::_detail::FixedString<33> m_gspApiKey;
        _impl::_detail::FixedString<256> m_bnetKey;
        bool m_shouldUseBeamAuth;
        unsigned __int64 m_loggingProductId;
        _impl::_detail::FixedString<129> m_loggingSecretKey;
        BILoggingPlatform m_BILoggingPlatform;
        bool m_automatedMetricsLogging;
    };
}

void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(void* self, const char* value);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(void* self, const char* value);
void bnet_impl_StringUtil_SafeCopy_char_char_u_int64(const char* source, char* destination, unsigned int size);

// src: PC_PDB_2019 0x142578f30
bnet::Product::Product(const char* beamKey, const char* name, const char* version,
                       const char* webPurifyKey, const char* gspKey)
{
    m_beamKey.Clear();
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(&m_beamKey, beamKey);
    m_webPurifyKey.Clear();
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(&m_webPurifyKey, webPurifyKey);
    m_oauthClientId.Clear();
    m_applicationId.Clear();
    m_notificationsProductId.Clear();
    m_gspApiKey.Clear();
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(&m_gspApiKey, gspKey);
    m_bnetKey.Clear();
    m_shouldUseBeamAuth = true;
    m_loggingProductId = 0;
    m_loggingSecretKey.Clear();
    m_BILoggingPlatform = kNone;
    m_automatedMetricsLogging = true;
    bnet_impl_StringUtil_SafeCopy_char_char_u_int64(name, m_name, sizeof(m_name));
    bnet_impl_StringUtil_SafeCopy_char_char_u_int64(version, m_version, sizeof(m_version));
}
}   // namespace ns_bnet_Product_ctor_char_char_char_char_char

// @f4 0x142579040
namespace ns_BSStaticStringT_40_dtor {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStaticStringT_40_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_BSStaticStringT_40_dtor

// @f4 0x142579060
namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_dtor {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStringT_char_40_FixedLengthMemoryManagementPol_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_dtor

// @f4 0x142579080
namespace ns_BSTSingletonSDM_dtor_BSBethesdaPlatform {
extern void* BSTSingletonSDMBase_pinstanceS_256;

void BSTSingletonSDM_dtor_BSBethesdaPlatform()
{
    BSTSingletonSDMBase_pinstanceS_256 = 0;
}
}   // namespace ns_BSTSingletonSDM_dtor_BSBethesdaPlatform

// @f4 0x142579090
namespace ns_BSTSingletonSDMBase_dtor_BSBethesdaPlatform {
extern void* BSTSingletonSDMBase_pinstanceS_256;

void BSTSingletonSDMBase_dtor_BSBethesdaPlatform()
{
    BSTSingletonSDMBase_pinstanceS_256 = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_BSBethesdaPlatform

// @f4 0x1425790a0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_dtor()
{
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_dtor

// @f4 0x1425790b0
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor

// @f4 0x1425790c0
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor

// @f4 0x1425790d0
namespace ns_bnet_CallbackWrapper_dtor_BSBethesdaPlatform {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_BSBethesdaPlatform(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_BSBethesdaPlatform

// @f4 0x1425790e0
namespace ns_FixedLengthMemoryManagementPol_char_40_dtor {
// Does nothing (an empty override or callback).
void FixedLengthMemoryManagementPol_char_40_dtor()
{
}
}   // namespace ns_FixedLengthMemoryManagementPol_char_40_dtor

// @f4 0x1425790f0
namespace ns_bnet_impl_FixedVector_int_32_0_bnet_impl_StdAllocator_int_dtor {
struct Obj {
    void* m_value;
};

void bnet_impl_FixedVector_int_32_0_bnet_impl_StdAllocator_int_dtor(Obj* self) { self->m_value = 0; }
}   // namespace ns_bnet_impl_FixedVector_int_32_0_bnet_impl_StdAllocator_int_dtor

// @f4 0x142579100
namespace ns_bnet_impl_FixedVector_dtor_BSBethesdaPlatform {
struct Obj {
    void* m_value;
};

void bnet_impl_FixedVector_dtor_BSBethesdaPlatform(Obj* self) { self->m_value = 0; }
}   // namespace ns_bnet_impl_FixedVector_dtor_BSBethesdaPlatform

// @f4 0x142579110
namespace ns_bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor

// @f4 0x142579120
namespace ns_bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor();
};

// Clears the flag if it is set.
void Object::bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor

// @f4 0x142579130
namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_ServerInfo_Protocol_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_dtor

// @f4 0x142579140
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_ServerInfo_Protocol_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_dtor

// @f4 0x142579150
namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor

// @f4 0x142579190
namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor

// @f4 0x1425791d0
namespace ns_bnet_UniquePtr_dtor_BSBethesdaPlatform {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_BSBethesdaPlatform(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_BSBethesdaPlatform

// @f4 0x142579210
namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_dtor {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_BSPlatform_BSTerminatedCallback_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_dtor

// @f4 0x142579250
namespace ns_bnet_UniquePtr_bnet_BaseCallback_dtor {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_BaseCallback_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseCallback_dtor

// @f4 0x142579290
namespace ns_std_Func_class_dtor_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform

// @f4 0x1425792c0
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_2

// @f4 0x1425792f0
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_3 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_3

// @f4 0x142579320
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_4 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_4

// @f4 0x142579350
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_5 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_5

// @f4 0x142579380
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_6 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_6(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_6

// @f4 0x1425793b0
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_7 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_7(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_7

// @f4 0x1425793e0
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_8 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_8(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_8

// @f4 0x142579410
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_9 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_9(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_9

// @f4 0x142579440
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_10

// @f4 0x142579470
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_11 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_11(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_11

// @f4 0x1425794a0
namespace ns_std_Func_class_dtor_BSBethesdaPlatform_12 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBethesdaPlatform_12(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBethesdaPlatform_12

// @f4 0x1425794d0
namespace ns_std_Tree_dtor_BSBethesdaPlatform {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_BSBethesdaPlatform(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor_BSBethesdaPlatform(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_BSBethesdaPlatform(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_Tree_dtor_BSBethesdaPlatform

// @f4 0x142579530
namespace ns_std_Tree_alloc_dtor_BSBethesdaPlatform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor_BSBethesdaPlatform(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_alloc_dtor_BSBethesdaPlatform

// @f4 0x142579570
namespace ns_std_Tree_buy_dtor_BSBethesdaPlatform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor_BSBethesdaPlatform(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_dtor_BSBethesdaPlatform

// @f4 0x1425795b0
namespace ns_std_Tree_comp_dtor_BSBethesdaPlatform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor_BSBethesdaPlatform(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_comp_dtor_BSBethesdaPlatform

// @f4 0x1425795f0
namespace ns_std_function_dtor_BSBethesdaPlatform {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSBethesdaPlatform();
};

void ObjectStub::std_function_dtor_BSBethesdaPlatform()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSBethesdaPlatform

// @f4 0x142579640
namespace ns_std_function_dtor_BSBethesdaPlatform_2 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSBethesdaPlatform_2();
};

void ObjectStub::std_function_dtor_BSBethesdaPlatform_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSBethesdaPlatform_2

// @f4 0x142579690
namespace ns_std_map_dtor_BSBethesdaPlatform {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_BSBethesdaPlatform(ListNode* firstNode, ListNode* lastNode);
};

void* std_map_dtor_BSBethesdaPlatform(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_BSBethesdaPlatform(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_map_dtor_BSBethesdaPlatform

// @f4 0x1425796f0
namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_dtor {
struct std_auto_ptr_Json_CharReader_dtor_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};


extern "C" void std_unique_ptr_BSStorage_std_default_delete_BSStorage_dtor(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        std_auto_ptr_Json_CharReader_dtor_VirtualTable* vtable = *(std_auto_ptr_Json_CharReader_dtor_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_dtor

// @f4 0x142579710
namespace ns_bnet_BNetOption_dtor {
extern const char string_2700[];
extern const char string_2697[];

bool bnet_impl_OnAssertFail(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

namespace bnet {

    template <class T, int N>
    class FixedVector {
    public:
        ~FixedVector() {
            m_count = 0;
        }

        size_t m_count;
        T m_data[N];
    };

    template <class T, bool CheckOnAccess = true>
    class Optional {
    public:
        ~Optional() {
            if (HasData()) {
                Clear();
            }
        }

        bool HasData() const {
            return m_hasData;
        }

        T& Get() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", string_2700, string_2697, 0x147)) {
                __debugbreak();
            }
            return *reinterpret_cast<T*>(m_storage);
        }

        void Destroy() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", string_2700, string_2697, 0x142)) {
                __debugbreak();
            }
            Get().~T();
        }

        void Clear() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", string_2700, string_2697, 0x13D)) {
                __debugbreak();
            }
            Destroy();
            m_hasData = false;
        }

        char m_storage[sizeof(T)];
        bool m_hasData;
    };

    class BNetOption {
    public:
        // src: PC_PDB_2019 0x142579710
        ~BNetOption();

        uint64_t m_allocator0;
        uint64_t m_allocator1;
        uint32_t m_userActivationSettings;
        uint32_t m_systemActivationSettings;
        void* m_logFct;
        uint32_t m_logMinSeverity;
        uint32_t m_pad24;
        void* m_assertFct;
        uint32_t m_jobThreadCount;
        uint32_t m_pad34;
        FixedVector<uint64_t, 32> m_threadAffinities;
        FixedVector<int, 32> m_threadPriorities;
        int m_threadSleepTime;
        uint32_t m_platformOptions;
        uint64_t m_formatCode[4];
        bool m_ignoreSslCertificate;
        uint8_t m_pad1F1[7];
        Optional<std::chrono::milliseconds, true> m_timeout;
    };

    // src: PC_PDB_2019 0x142579710
    BNetOption::~BNetOption() {
    }

}
}   // namespace ns_bnet_BNetOption_dtor

// @f4 0x1425797b0
namespace ns_BSPlatform_BSBNetEnvironment_dtor {
// The game heap: a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pMemory, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct DynamicMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT {
public:
    ~BSStringT() {
        T* pOld = pString;
        if (pOld) {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }
    T* pString;
    unsigned int uiUnknown08;
    unsigned int uiUnknown0C;
};

namespace BSPlatform {
enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment {
public:
    ~BSBNetEnvironment();

    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// src: PC_PDB_2019 0x1425797b0
BSBNetEnvironment::~BSBNetEnvironment() {}
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_dtor

// @f4 0x142579910
namespace ns_BSPlatform_BSBizIntEventManager_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(void*, char*, bool);
extern void MemoryManager_UpdateInitState(void*, unsigned*);

// src: PDB 1.10.155
template <class CharT, int N>
struct FixedLengthMemoryManagementPol
{
	CharT pMemberString[N];
};

// src: PDB 1.10.155
template <class CharT, int N>
struct DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155
template <class CharT, int N, template <class, int> class MemoryManagementPol>
struct BSStringT;

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, FixedLengthMemoryManagementPol> : FixedLengthMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		if (pString != nullptr)
			pString = nullptr;
	}
};

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, DynamicMemoryManagementPol> : DynamicMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		CharT* accountId = pString;
		if (accountId != nullptr)
		{
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, accountId, false);
			pString = nullptr;
		}
	}
};

// src: PDB 1.10.155
template <int N>
struct BSStaticStringT : BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace BSPlatform
{
	// src: PDB 1.10.155
	class BSBizIntEventManager
	{
	public:
		enum TrackedMenuType : int { };

		BSStaticStringT<40> sSessionUuid;
		BSStaticStringT<40> sPersistentUuid;
		BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;
		TrackedMenuType eMenuTypeOn;
		bool bDidInitialDauEvent;

		~BSBizIntEventManager();
	};

	// src: PC_PDB_2019 0x142579910
	BSBizIntEventManager::~BSBizIntEventManager() {}
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_dtor

// @f4 0x1425799b0
namespace ns_bnet_BaseCallback_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_BaseCallback_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_BaseCallback_dtor

// @f4 0x1425799c0
namespace ns_bnet_ServerInfo_dtor {
void bnet_ServerInfo_UrlPort_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_ServerInfo_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0x230, 0x14, bnet_ServerInfo_UrlPort_dtor);
}
}   // namespace ns_bnet_ServerInfo_dtor

// @f4 0x1425799e0
namespace ns_bnet_ServerInfo_UrlPort_dtor {
struct Obj {
    char m_pad_0x0[0x228];
    unsigned char m_value;
};

void bnet_ServerInfo_UrlPort_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_bnet_ServerInfo_UrlPort_dtor

// @f4 0x142579a00
namespace ns_bnet_impl_FixedString_operator_assign_BSBethesdaPlatform {
struct bnet_impl_FixedString_operator_assign_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(bnet_impl_FixedString_operator_assign_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_BSBethesdaPlatform();
};

bnet_impl_FixedString_operator_assign_BSBethesdaPlatform::bnet_impl_FixedString_operator_assign_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_BSBethesdaPlatform

// @f4 0x142579a30
namespace ns_bnet_impl_FixedString_operator_assign_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char {
struct Str {
    Str(Str& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(Str* dest, char* source, size_t length);

Str::Str(Str& other)
{
    length = 0;
    buffer[0] = 0;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(this, other.buffer, other.length);
    other.length = 0;
    other.buffer[0] = 0;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char

// @f4 0x142579a80
namespace ns_bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2 {
struct bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2();
};

bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2::bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_BSBethesdaPlatform_2

// @f4 0x142579ab0
namespace ns_bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform {
struct bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform();
};

bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform::bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform

// @f4 0x142579ae0
namespace ns_bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_2 {
// FixedString move assignment operator // src: PDB 1.10.155
struct FixedString {
    char        pad[8];       // offset 0
    int64_t     m_length;     // offset 8
    char        m_buffer[257];// offset 0x10
};

// Append member function // src: PDB 1.10.155
void __fastcall bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(FixedString* self, const char* src, int64_t length);

FixedString* __fastcall bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_2(FixedString* self, FixedString* other)
{
    self->m_length = 0;
    self->m_buffer[0] = 0;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(self, other->m_buffer, other->m_length);
    other->m_length = 0;
    other->m_buffer[0] = 0;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_2

// @f4 0x142579b30
namespace ns_bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3 {
struct bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3;
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3();
};

bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3::bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_BSBethesdaPlatform_3

// @f4 0x142579b60
namespace ns_bnet_BNetErrorResult_operator_assign {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <class C, int N, int A, int B, class Alloc> class FixedStringBase;
template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString() throw() : m_pad(0), m_size(0) { m_text[0] = 0; }
private:
    void Append(const C* s, size_t n) throw();
    friend class _impl::FixedString<N, A, B, Alloc>;

protected:
    void* m_pad;            // 0x00
    size_t m_size;          // 0x08
    C m_text[N];            // 0x10
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
    FixedString& operator=(FixedString&& other) throw()
    {
        this->m_size = 0;
        this->m_text[0] = 0;
        this->Append(other.m_text, other.m_size);
        other.m_size = 0;
        other.m_text[0] = 0;
        return *this;
    }
};
}

class BNetError {
public:
    int code;
    int pad;
};

class BNetErrorResult {
public:
    BNetErrorResult& operator=(BNetErrorResult&& other);

    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

// src: PC_PDB_2019 0x142579b60
BNetErrorResult& BNetErrorResult::operator=(BNetErrorResult&& other)
{
    m_error = other.m_error;
    m_message = static_cast<_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message);
    return *this;
}
}
}   // namespace ns_bnet_BNetErrorResult_operator_assign

// @f4 0x142579d40
namespace ns_std_Tree_const_iterator_operator_dec_BSBethesdaPlatform {
void std_Tree_unchecked_const_iterator_operator_dec_BSBethesdaPlatform(void* apThis);

void* std_Tree_const_iterator_operator_dec_BSBethesdaPlatform(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_BSBethesdaPlatform(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_const_iterator_operator_dec_BSBethesdaPlatform

// @f4 0x142579d60
namespace ns_std_Tree_iterator_operator_dec_BSBethesdaPlatform {
struct TreeNode;

struct TreeIterator
{
    TreeNode* node;

    TreeIterator& std_Tree_iterator_operator_dec_BSBethesdaPlatform();
};

TreeIterator& std_Tree_unchecked_const_iterator_operator_dec_BSBethesdaPlatform(TreeIterator& iterator);

TreeIterator& TreeIterator::std_Tree_iterator_operator_dec_BSBethesdaPlatform()
{
    std_Tree_unchecked_const_iterator_operator_dec_BSBethesdaPlatform(*this);
    return *this;
}
}   // namespace ns_std_Tree_iterator_operator_dec_BSBethesdaPlatform

// @f4 0x142579d80
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_BSBethesdaPlatform {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    TreeIterator& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator& TreeIterator::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_BSBethesdaPlatform

// @f4 0x142579e00
namespace ns_std_default_delete_BSStorage_operator_call {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void std_default_delete_BSStorage_operator_call(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::std_default_delete_BSStorage_operator_call(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace ns_std_default_delete_BSStorage_operator_call

// @f4 0x142579e20
namespace ns_std_less_unsigned_int64_operator_call {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool std_less_unsigned_int64_operator_call(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}
}   // namespace ns_std_less_unsigned_int64_operator_call

// @f4 0x142579e30
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const bnet_BaseCallback_vftable[];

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

    EventSink* bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor(uint32_t flags)
{
    vftable = bnet_BaseCallback_vftable;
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
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor

// @f4 0x142579e80
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor {
extern char bnet_BaseCallback_vftable;                 // ??_7BaseCallback@bnet@@6B@
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00

    Cls* bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags);
};

Cls* Cls::bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags)
{
    vtbl = &bnet_BaseCallback_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor

// @f4 0x142579ed0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_BSBethesdaPlatform {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_CallbackWrapper_scalar_deleting_dtor_BSBethesdaPlatform(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_BSBethesdaPlatform

// @f4 0x142579f20
namespace ns_BSPlatform_BSBNetAccountManager_scalar_deleting_dtor {
struct CallbackOwner;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSPlatform_BSBNetAccountManager_dtor(CallbackOwner* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CallbackOwner* BSPlatform_BSBNetAccountManager_scalar_deleting_dtor(CallbackOwner* object, unsigned flags)
{
    BSPlatform_BSBNetAccountManager_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_scalar_deleting_dtor

// @f4 0x142579f80
namespace ns_BSPlatform_BSBethesdaPlatform_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSBethesdaPlatform_dtor(void*, int);

void* BSPlatform_BSBethesdaPlatform_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSBethesdaPlatform_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSBethesdaPlatform_scalar_deleting_dtor

// @f4 0x142579fe0
namespace ns_BSPlatform_BSCoreServicesManager_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StorageOwner
{
    void BSPlatform_BSCoreServicesManager_dtor();
};

StorageOwner* BSPlatform_BSCoreServicesManager_scalar_deleting_dtor(StorageOwner* object, uint32_t deletionFlags)
{
    object->BSPlatform_BSCoreServicesManager_dtor();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPlatform_BSCoreServicesManager_scalar_deleting_dtor

// @f4 0x14257a040
namespace ns_BSPlatform_BSCreationClubManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSCreationClubManager_dtor(void*, int);

void* BSPlatform_BSCreationClubManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSCreationClubManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSCreationClubManager_scalar_deleting_dtor

// @f4 0x14257a0a0
namespace ns_BSPlatform_BSModsManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSModsManager_dtor(void*, int);

void* BSPlatform_BSModsManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSModsManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSModsManager_scalar_deleting_dtor

// @f4 0x14257a100
namespace ns_BSPlatform_BSTerminatedCallback_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    BaseCallback* BSPlatform_BSTerminatedCallback_scalar_deleting_dtor(uint32_t deleteFlags);
};

BaseCallback* BaseCallback::BSPlatform_BSTerminatedCallback_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->BaseCallback::~BaseCallback();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}
}   // namespace ns_BSPlatform_BSTerminatedCallback_scalar_deleting_dtor

// @f4 0x14257a150
namespace ns_bnet_BaseCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_BaseCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_BaseCallback_scalar_deleting_dtor

// @f4 0x14257a1b0
namespace ns_bnet_impl_Memory_Allocate {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*bnet_impl_Memory_s_allocator)(void);

void bnet_impl_Memory_Allocate(void)
{
    bnet_impl_Memory_s_allocator();
    return;
}
}   // namespace ns_bnet_impl_Memory_Allocate

// @f4 0x14257a1c0
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform {
struct FixedString;

extern FixedString* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern unsigned char string_2710[];

size_t bnet_impl_StringUtil_CodePointLength_char(const FixedString* source);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(FixedString* object, const FixedString* source, size_t length);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int code, const void* location, const char* message);

void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform(FixedString* object, const FixedString* source)
{
    if (source == NULL)
    {
        if (bnet_Logger_s_logFct == source)
            return;
        if (bnet_Logger_s_minSeverity > 4)
            return;
        if (bnet_Logger_s_maxDetail < 0)
            return;
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        return;
    }

    size_t length = bnet_impl_StringUtil_CodePointLength_char(source);
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(object, source, length);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform

// @f4 0x14257a230
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* category, const char* message);

__forceinline void LogWarning(const char* message) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, message);
    }
}

struct FixedStringBuffer {
    void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(const char* source, size_t length);

    uint64_t unk00;
    size_t size;
    char buffer[0x100];
};

// Appends up to length characters of source.
void FixedStringBuffer::bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(const char* source, size_t length) {
    if (source) {
        if (length) {
            if (size + length > 0xff) {
                LogWarning("Source is bigger than available space on buffer");
            }
            size_t available = 0xff - size;
            size_t count = std::min(available, length);
            memcpy(buffer + size, source, count);
            size += count;
            buffer[size] = 0;
        }
    } else if (length) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2

// @f4 0x14257a330
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3 {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710;

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* channel, const char* message);

template <class T>
inline const T& Min(const T& a, const T& b)
{
    return a < b ? a : b;
}

struct FixedString_14257a330
{
    void* unknown00;            // 0x00
    size_t length;              // 0x08
    char text[0x100];           // 0x10

    void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(const char* string, size_t count);
};

// Appends up to count characters, clamped to the 255-character capacity
// (src: STRING "Appending FixedString with nullptr").
void FixedString_14257a330::bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(const char* string, size_t count)
{
    if (string)
    {
        if (count)
        {
            size_t space = 0xff - length;
            size_t copied = Min(count, space);
            memcpy(text + length, string, copied);
            length += copied;
            text[length] = 0;
        }
    }
    else if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
    {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3

// @f4 0x14257a3e0
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4 {
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
extern "C" void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(void* self, const char* str, uint64_t len);
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;
extern "C" const char string_2710[];
extern "C" const char string_2708[];

extern "C" void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4(void* self, const char* str)
{
    if (str == nullptr) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2708);
        }
        return;
    }
    uint64_t len = bnet_impl_StringUtil_CodePointLength_char(str);
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(self, str, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_4

// @f4 0x14257a450
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct FixedString_14257a450 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x21];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_14257a450::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x20)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x20) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5

// @f4 0x14257a560
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6 {
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
extern "C" void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7(void* self, const char* str, uint64_t len);
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;
extern "C" const char string_2710[];
extern "C" const char string_2708[];

extern "C" void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6(void* self, const char* str)
{
    if (str == nullptr) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2708);
        }
        return;
    }
    uint64_t len = bnet_impl_StringUtil_CodePointLength_char(str);
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7(self, str, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_6

// @f4 0x14257a5d0
namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern uint8_t string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const void* category, const char* message);

// A string in a fixed 128-byte buffer.
struct FixedString128 {
    void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7(const char* source, size_t length);

    uint64_t unk00;
    size_t length;
    char data[0x81];
};

// Appends length characters of source, truncating at the buffer size.
void FixedString128::bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7(const char* source, size_t count) {
    if (source) {
        if (count) {
            if (length + count > 0x80 && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Source is bigger than available space on buffer");
            }
            size_t available = 0x80 - length;
            size_t copied = std::min(available, count);
            memcpy(data + length, source, copied);
            length += copied;
            data[length] = 0;
        }
    } else if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7

// @f4 0x14257a7d0
namespace ns_BSWideToMultiByteChar {
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern "C" int BSWideToMultiByteChar(const wchar_t* lpWideCharStr, char* lpMultiByteStr, int cbMultiByte)
{
    return WideCharToMultiByte(0xFDE9, 0, lpWideCharStr, -1, lpMultiByteStr, cbMultiByte, nullptr, nullptr);
}
}   // namespace ns_BSWideToMultiByteChar

// @f4 0x14257a830
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_BaseClone {
// src: PC_PDB_2019 0x14257a830

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_BaseClone

// @f4 0x14257a8a0
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x14257a8a0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_BaseClone

// @f4 0x14257a910
namespace ns_bnet_CallbackWrapper_Call_BSBethesdaPlatform {
struct ResultText
{
    size_t capacity;
    size_t length;
    char text[256];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct OperationResult
{
    uint64_t status;
    ResultText message;
};

typedef void (*OperationCallback)(uint64_t operationId, const OperationResult& result,
    void* userData, const uint64_t& requestToken);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    OperationResult result;
    void* userData;
    struct Request
    {
        uint64_t token;
        OperationCallback callback;

        void Notify(uint64_t id, const OperationResult& result, void* context) const
        {
            return callback(id, result, context, token);
        }
    } request;

    void bnet_CallbackWrapper_Call_BSBethesdaPlatform();
};

extern const char string_2719[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* filename, int line);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(ResultText* destination, const char* text, size_t length);

void OnlineOperation::bnet_CallbackWrapper_Call_BSBethesdaPlatform()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", string_2719, 131))
    {
        __debugbreak();
    }

    void* context = userData;
    if (!hasResult)
    {
        OperationResult empty;
        result.status = 0;
        result.message.Clear();
        empty.status = 0;
        empty.message.Clear();
        bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(&result.message, empty.message.text, empty.message.length);
    }
    return request.Notify(operationId, result, context);
}
}   // namespace ns_bnet_CallbackWrapper_Call_BSBethesdaPlatform

// @f4 0x14257a9c0
namespace ns_BSPlatform_BSTerminatedCallback_Call {
// The part's setting at +0xa.  src: reasoned name
struct Part {
    char unknown000[0xa];
    uint8_t setting;
};

// An object with an optional part at +0x450.  src: reasoned name
struct Owner {
    char unknown000[0x450];
    Part* part;

    void BSPlatform_BSTerminatedCallback_Call();
};

// Sets the part's setting to 0, if there is a part.
void Owner::BSPlatform_BSTerminatedCallback_Call()
{
    if (part)
        part->setting = 0;
}
}   // namespace ns_BSPlatform_BSTerminatedCallback_Call

// @f4 0x14257a9e0
namespace ns_BSPlatform_BSAsyncRequestBase_CancelRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void bnet_AsyncOperationProxy_Cancel(void*);

void BSPlatform_BSAsyncRequestBase_CancelRequest(Object* apArg1)
{
    bnet_AsyncOperationProxy_Cancel(&apArg1->m8);
}
}   // namespace ns_BSPlatform_BSAsyncRequestBase_CancelRequest

// @f4 0x14257a9f0
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSBethesdaPlatform {
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_BSBethesdaPlatform()
{
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSBethesdaPlatform

// @f4 0x14257aa00
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSBethesdaPlatform_2 {
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_BSBethesdaPlatform_2()
{
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSBethesdaPlatform_2

// @f4 0x14257aa10
namespace ns_bnet_CallbackWrapper_Clone_BSBethesdaPlatform {
struct Cb_14257aa10 {};
struct bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor {
    Cb_14257aa10* ptr;
    void (*deleter)(Cb_14257aa10*);
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor();
};
struct Wrapper {
    typedef bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor UniquePtrCb;
    struct UniquePtrWrap {
        Wrapper* ptr;
        void (*deleter)(Wrapper*);
        ~UniquePtrWrap() {
            if (deleter) {
                deleter(ptr);
            }
        }
    };
    UniquePtrCb bnet_CallbackWrapper_Clone() const;
};

Wrapper::UniquePtrWrap bnet_CallbackFactory_Create_BSBethesdaPlatform(const Wrapper&);
Wrapper::UniquePtrCb bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform(Wrapper::UniquePtrWrap&&);

// src: PC_PDB_2019 0x14257aa10
Wrapper::UniquePtrCb Wrapper::bnet_CallbackWrapper_Clone() const {
    return bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform(bnet_CallbackFactory_Create_BSBethesdaPlatform(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_BSBethesdaPlatform

// @f4 0x14257aa70
namespace ns_BSPlatform_BSTerminatedCallback_Clone {
namespace BSPlatform
{
class BSBethesdaPlatform;
class BSTerminatedCallback;
}

namespace bnet
{
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;
    void (*m_deleter)(void*);
};
}

// bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor
{
public:
    template <class U>
    bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor(bnet::UniquePtr<U>&& other)
    {
        m_ptr = other.m_ptr;
        m_deleter = other.m_deleter;
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

namespace bnet
{
class CallbackFactory
{
public:
    template <class CallbackType, class Arg1>
    static UniquePtr<CallbackType> Create(Arg1&& arg1);
};

enum BNetError;
class HttpResponseInfo;

template <class Result, class Status>
class Callback
{
public:
    virtual ~Callback();
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor Clone() const = 0;

    unsigned char storage[1096];
};
}

namespace BSPlatform
{
class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor Clone() const;

    BSBethesdaPlatform* pBethesdaPlatform;
};

// src: PC_PDB_2019 0x14257aa70
bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor BSTerminatedCallback::Clone() const
{
    return bnet::CallbackFactory::Create<BSTerminatedCallback>(pBethesdaPlatform);
}
}
}   // namespace ns_BSPlatform_BSTerminatedCallback_Clone

// @f4 0x14257aae0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_Create {
namespace BSPlatform {

class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    virtual ~BSBethesdaPlatform();
    char data[384];
};

}

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_224[392];

// src: PC_PDB_2019 0x14257aae0
BSPlatform::BSBethesdaPlatform* BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Create()
{
    void* buffer = BSTSingletonSDMOpStaticBuffer_cBuffer_224;
    return ::new (buffer) BSPlatform::BSBethesdaPlatform();
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_Create

// @f4 0x14257ab30
namespace ns_bnet_impl_Memory_Deallocate {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void);

void bnet_impl_Memory_Deallocate(void)
{
    bnet_impl_detail_ToValue_ctor_helper();
    return;
}
}   // namespace ns_bnet_impl_Memory_Deallocate

// @f4 0x14257ab50
namespace ns_bnet_detail_Optional_DestroyData_BSBethesdaPlatform {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char string_2697;
extern "C" char string_2700;

struct Cls {
    uint8_t unk00[8];
    uint8_t hasData;
};

extern "C" void bnet_detail_Optional_DestroyData_BSBethesdaPlatform(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_DestroyData_BSBethesdaPlatform

// @f4 0x14257abf0
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_DestroyData {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* string_2697;
extern "C" const char string_2700[];

struct Cls {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void bnet_detail_Optional_bnet_ServerInfo_Protocol_DestroyData(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", string_2700, &string_2697, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", string_2700, &string_2697, 0x142)) {
            __debugbreak();
        }
        if (self->hasData == 0) {
            if (bnet_impl_OnAssertFail("HasData()", string_2700, &string_2697, 0x147)) {
                __debugbreak();
            }
        }
    }
    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_DestroyData

// @f4 0x14257aca0
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetError {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetError(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetError

// @f4 0x14257acb0
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_GetError {
// A node with four leading pointers and a payload pointer at offset 0x20.
struct PayloadHolderE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_GetError(PayloadHolderE* self)
{
    return self->payload;
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_GetError

// @f4 0x14257acc0
namespace ns_bnet_BaseCallback_GetError {
namespace bnet {
class BaseCallback;

int bnet_BaseCallback_GetError(const BaseCallback*)
{
    return 0;
}
}
}   // namespace ns_bnet_BaseCallback_GetError

// @f4 0x14257acd0
namespace ns_BSPlatform_BSBethesdaPlatform_GetLanguageCode {
extern "C" {
    extern void* string_2;
}

struct BSPlatform_BSBethesdaPlatform_GetLanguageCode_Struct {
    uint8_t unk00[0x90];
    void* unk90;
};

extern "C" void* BSPlatform_BSBethesdaPlatform_GetLanguageCode(BSPlatform_BSBethesdaPlatform_GetLanguageCode_Struct* self)
{
    void* p = self->unk90;
    void* fallback = (void*)&string_2;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetLanguageCode

// @f4 0x14257acf0
namespace ns_bnet_BdkMemoryLogT_GetName {
// src: reasoned name

extern unsigned char string_2707[];

void* bnet_BdkMemoryLogT_GetName()
{
    return string_2707;
}
}   // namespace ns_bnet_BdkMemoryLogT_GetName

// @f4 0x14257ad00
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetOperationId {
// A node whose payload pointer sits at offset 8.
struct PayloadHolderF {
    void* unk00;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetOperationId(PayloadHolderF* self)
{
    return self->payload;
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetOperationId

// @f4 0x14257ad10
namespace ns_bnet_detail_Optional_GetRefData_BSBethesdaPlatform {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" const char string_2697[];
extern "C" const char string_2700[];

struct bnet_detail_Optional_GetRefData_BSBethesdaPlatform_Struct
{
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" bnet_detail_Optional_GetRefData_BSBethesdaPlatform_Struct* bnet_detail_Optional_GetRefData_BSBethesdaPlatform(bnet_detail_Optional_GetRefData_BSBethesdaPlatform_Struct* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", string_2700, (void*)string_2697, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", string_2700, (void*)string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_GetRefData_BSBethesdaPlatform

// @f4 0x14257ad80
namespace ns_bnet_detail_Optional_GetRefData_BSBethesdaPlatform_2 {
extern "C" uint8_t bnet_impl_OnAssertFail(const char* expr, const char* msg, const char* file, uint32_t line);
extern "C" char string_2697;
extern "C" char string_2700;

struct bnet_detail_Optional_GetRefData_BSBethesdaPlatform_2_Struct {
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" bnet_detail_Optional_GetRefData_BSBethesdaPlatform_2_Struct* bnet_detail_Optional_GetRefData_BSBethesdaPlatform_2(bnet_detail_Optional_GetRefData_BSBethesdaPlatform_2_Struct* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_GetRefData_BSBethesdaPlatform_2

// @f4 0x14257adc0
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char string_2697;
extern "C" char string_2700;

struct Cls {
    uint32_t unk00;
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform

// @f4 0x14257ae30
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform_2 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char string_2697;
extern "C" char string_2700;

struct Cls {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform_2(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform_2

// @f4 0x14257af20
namespace ns_BSTSingletonSDM_InitSDM_BSBethesdaPlatform {
namespace BSPlatform
{
class BSBethesdaPlatform
{
public:
	BSBethesdaPlatform();
};
}

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Buffer>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase :
	public Traits,
	public BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>
{
	static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_224[];

// src: PC_PDB_2019 0x14257af20
template <>
void BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::InitSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_256 == 0) {
		void* buf = BSTSingletonSDMOpStaticBuffer_cBuffer_224;
		BSTSingletonSDMBase_pinstanceS_256 = new (buf) BSPlatform::BSBethesdaPlatform();
	}
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSBethesdaPlatform

// @f4 0x14257af60
namespace ns_BSTSingletonSDMBase_InitSDM_BSBethesdaPlatform {
namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        BSBethesdaPlatform();
    };
}

template<class T0>
struct BSTSingletonSDMOpStaticBuffer
{
};

template<class T0, class T1>
struct BSTSDMTraits
{
};

template<class T0>
struct BSTSingletonSDMBase;

template<class T0, class T1>
struct BSTSingletonSDMBase<BSTSDMTraits<T0, T1> > : public BSTSDMTraits<T0, T1>, public T1
{
};

template<class T0, template<class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
extern BSPlatform::BSBethesdaPlatform BSTSingletonSDMOpStaticBuffer_cBuffer_224[1];

// src: twin of 0x14257af20, RTTI 0x1438ada90
template<class T0, template<class> class T1>
void BSTSingletonSDM<T0, T1>::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_256 == nullptr)
    {
        T0* pBuffer = BSTSingletonSDMOpStaticBuffer_cBuffer_224;
        BSTSingletonSDMBase_pinstanceS_256 = new (pBuffer) T0;
    }
}

template struct BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>;
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSBethesdaPlatform

// @f4 0x14257b020
namespace ns_BSTSingletonSDM_KillSDM_BSBethesdaPlatform {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSPlatform_BSBethesdaPlatform {
public:
    virtual ~BSPlatform_BSBethesdaPlatform();
};

extern BSPlatform_BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>
struct BSPlatform_BSBethesdaPlatformSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_256) {
        BSTSingletonSDMBase_pinstanceS_256->~BSPlatform_BSBethesdaPlatform();
        BSTSingletonSDMBase_pinstanceS_256 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSBethesdaPlatform

// @f4 0x14257b050
namespace ns_BSTSingletonSDMBase_KillSDM_BSBethesdaPlatform {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSPlatform_BSBethesdaPlatform {
public:
    virtual ~BSPlatform_BSBethesdaPlatform();
};

extern BSPlatform_BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>
struct BSPlatform_BSBethesdaPlatformSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_256) {
        BSTSingletonSDMBase_pinstanceS_256->~BSPlatform_BSBethesdaPlatform();
        BSTSingletonSDMBase_pinstanceS_256 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSBethesdaPlatform

// @f4 0x14257b0a0
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MakePtr {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint64_t value, uint64_t source, uint64_t context, uint32_t flags);
};

uint64_t bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MakePtr(Object* object, uint64_t value, uint64_t source, uint64_t context)
{
    object->unknown020(value, source, context, 0);
    return value;
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MakePtr

// @f4 0x14257b0c0
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr {
// bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr

// @f4 0x14257b0e0
namespace ns_bnet_CallbackWrapper_MakePtr_BSBethesdaPlatform {
class CallbackWrapper_14257b0e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14257b0e0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14257b0e0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_BSBethesdaPlatform_2(CallbackWrapper_14257b0e0& source);
bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14257b0e0.
class CallbackWrapper_14257b0e0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor MakePtr();
};

// src: PC_PDB_2019 0x14257b0e0
bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor CallbackWrapper_14257b0e0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform(bnet_CallbackFactory_Create_BSBethesdaPlatform_2(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_BSBethesdaPlatform

// @f4 0x14257b160
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MoveData {
// bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MoveData: 88 bytes.
// Real name (PC_PDB_2019): bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData
// Declaration: bnet::BNetErrorResult&& bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData()
// Decorated: ?MoveData@?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@bnet@@QEAA$$QEAVBNetErrorResult@2@XZ
// Original source file: BSPlatform/BSBethesdaPlatform.cpp
// Tag it: // src: PC_PDB_2019 0x14257b160   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14257b160` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace bnet
{
	typedef __int64 BNetError;

	namespace _impl
	{
		template <class T> class StdAllocator
		{
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString() : m_length(0)
				{
					m_buffer[0] = 0;
				}

				FixedString& operator=(const FixedString& rhs)
				{
					m_length = 0;
					m_buffer[0] = 0;
					Append(rhs.m_buffer, rhs.m_length);
					return *this;
				}

			private:
				void Append(const C* apString, unsigned __int64 auiLength);

				Alloc m_allocator;
				unsigned __int64 m_length;
				C m_buffer[N];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		};
	}

	class BNetErrorResult
	{
	public:
		BNetErrorResult() : m_error(0)
		{
		}

		BNetError m_error;
		_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
	};

	struct EmptyStatus
	{
	};

	class BaseCallback
	{
	public:
		virtual ~BaseCallback();
	};

	template <class T, class S> class Callback : public BaseCallback
	{
	public:
		T&& MoveData()
		{
			if (!m_dataSet)
				m_data = T();
			return std::move(m_data);
		}

		unsigned __int64 m_operationId;
		bool m_dataSet;
		T m_data;
		BNetError m_error;
		S m_status;
	};

	// src: PC_PDB_2019 0x14257b160
	template BNetErrorResult&& Callback<BNetErrorResult, EmptyStatus>::MoveData();
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MoveData

// @f4 0x14257b460
namespace ns_std_Tree_buy_Buynode0_BSBethesdaPlatform {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
    uint64_t key;
    void* request;
};

struct NodeAllocator
{
    static TreeNode* allocate(size_t count)
    {
        void* memory = MemoryManager::Instance().Allocate(count * sizeof(TreeNode), 0, false);
        if (memory == 0)
            std::_Xbad_alloc();
        return static_cast<TreeNode*>(memory);
    }
    static __forceinline void deallocate(TreeNode* node, size_t)
    {
        MemoryManager::Instance().Deallocate(node, false);
    }
    static void construct(TreeNode** where, TreeNode* const& value)
    {
        ::new (static_cast<void*>(where)) TreeNode*(value);
    }
};

struct TreeBuy : NodeAllocator
{
    TreeNode* myhead;

    TreeNode* std_Tree_buy_Buynode0_BSBethesdaPlatform();
};

TreeNode* TreeBuy::std_Tree_buy_Buynode0_BSBethesdaPlatform()
{
    TreeNode* node = allocate(1);
    try
    {
        construct(&node->left, myhead);
        construct(&node->parent, myhead);
        construct(&node->right, myhead);
    }
    catch (...)
    {
        deallocate(node, 1);
        throw;
    }
    return node;
}
}   // namespace ns_std_Tree_buy_Buynode0_BSBethesdaPlatform

// @f4 0x14257b520
namespace ns_std_Tree_Destroy_if_not_nil_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_Destroy_if_not_nil_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b560
namespace ns_std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
struct AsyncRequestNode {
    AsyncRequestNode* Left;
    AsyncRequestNode* Parent;
    AsyncRequestNode* Right;
    uint8_t Color;
    uint8_t Isnil;
    uint8_t pad[0x16];
};

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool releaseNode);
void std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(void* map, AsyncRequestNode* root);
}

// Erases a whole subtree, freeing each node once its children are gone.
void std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(void* map, AsyncRequestNode* root)
{
    AsyncRequestNode* last = root;
    AsyncRequestNode* node = root;
    if (node->Isnil == 0) {
        do {
            std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(map, node->Right);
            node = node->Left;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, last, false);
            last = node;
        } while (node->Isnil == 0);
    }
}
}   // namespace ns_std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b5e0
namespace ns_std_Tree_alloc_Freeheadnode_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_alloc_Freeheadnode_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b620
namespace ns_std_Tree_buy_Freenode0_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_Freenode0_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b7f0
namespace ns_std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
struct Node {
    Node* left;
    Node* parent;
    Node* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree {
    Node* root;
};

extern "C" void std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(Tree* self, Node* node)
{
    Node* successor = node->right;
    node->right = successor->left;
    Node* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b850
namespace ns_std_Tree_val_Max_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node {
    Node* left;    // 00
    Node* parent;  // 08
    Node* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Max); the rightmost node below the given one. Name unknown.
Node* std_Tree_val_Max_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(Node* node)
{
    while (!node->right->isnil) {
        node = node->right;
    }
    return node;
}
}   // namespace ns_std_Tree_val_Max_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b880
namespace ns_std_Tree_val_Min_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node {
    Node* left;    // 00
    Node* parent;  // 08
    Node* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Min); the leftmost node below the given one. Name unknown.
Node* std_Tree_val_Min_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(Node* node)
{
    while (!node->left->isnil) {
        node = node->left;
    }
    return node;
}
}   // namespace ns_std_Tree_val_Min_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b8a0
namespace ns_std_Tree_unchecked_const_iterator_Mynode_BSBethesdaPlatform {
__int64 std_Tree_unchecked_const_iterator_Mynode_BSBethesdaPlatform(const __int64* value)
{
    return *value;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_Mynode_BSBethesdaPlatform

// @f4 0x14257b8b0
namespace ns_std_Tree_val_Myval_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
// A node whose pointer block starts at offset 0x20.
struct PayloadHolderG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* block;
};

// Returns the address of the node's pointer block.
void** std_Tree_val_Myval_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(PayloadHolderG* self)
{
    return &self->block;
}
}   // namespace ns_std_Tree_val_Myval_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b8c0
namespace ns_std_Tree_val_Parent_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
// A node whose pointer block starts at offset 8.
struct PayloadHolderH {
    void* unk00;
    void* block;
};

// Returns the address of the node's pointer block.
void** std_Tree_val_Parent_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(PayloadHolderH* self)
{
    return &self->block;
}
}   // namespace ns_std_Tree_val_Parent_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257b8d0
namespace ns_std_Func_class_Reset_BSBethesdaPlatform {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform

// @f4 0x14257b920
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_2 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_2(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_2

// @f4 0x14257b970
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_3 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_3(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_3

// @f4 0x14257b9c0
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_4 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_4(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_4

// @f4 0x14257ba10
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_5 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_5(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_5

// @f4 0x14257ba60
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_6 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_6(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_6

// @f4 0x14257bab0
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_7 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_7(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_7

// @f4 0x14257bb00
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_8 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_8(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_8

// @f4 0x14257bb50
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_9 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_9(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_9

// @f4 0x14257bba0
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_10 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_10(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_10

// @f4 0x14257bbf0
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_11 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_11(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_11

// @f4 0x14257bc40
namespace ns_std_Func_class_Reset_BSBethesdaPlatform_12 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSBethesdaPlatform_12(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSBethesdaPlatform_12

// @f4 0x14257bcc0
namespace ns_std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool sentinel;
};

struct OrderedTree
{
    TreeNode* header;

    void std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(TreeNode* pivot);
};

void OrderedTree::std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(TreeNode* pivot)
{
    TreeNode* promoted = pivot->left;
    pivot->left = promoted->right;
    if (!promoted->right->sentinel)
        promoted->right->parent = pivot;
    promoted->parent = pivot->parent;
    if (pivot == header->parent)
        header->parent = promoted;
    else if (pivot == pivot->parent->right)
        pivot->parent->right = promoted;
    else
        pivot->parent->left = promoted;
    promoted->right = pivot;
    pivot->parent = promoted;
}
}   // namespace ns_std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void

// @f4 0x14257bd20
namespace ns_std_Func_class_Set_BSBethesdaPlatform {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void std_Func_class_Set_BSBethesdaPlatform(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::std_Func_class_Set_BSBethesdaPlatform(void* object) {
    unk18 = object;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform

// @f4 0x14257bd30
namespace ns_std_Func_class_Set_BSBethesdaPlatform_2 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_BSBethesdaPlatform_2(PayloadHolderI* self, void* value)
{
    self->payload = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_2

// @f4 0x14257bd40
namespace ns_std_Func_class_Set_BSBethesdaPlatform_3 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderJ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_BSBethesdaPlatform_3(PayloadHolderJ* self, void* value)
{
    self->payload = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_3

// @f4 0x14257bd50
namespace ns_std_Func_class_Set_BSBethesdaPlatform_4 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_BSBethesdaPlatform_4(PayloadHolderK* self, void* value)
{
    self->payload = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_4

// @f4 0x14257bd60
namespace ns_std_Func_class_Set_BSBethesdaPlatform_5 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_5(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_5

// @f4 0x14257bd70
namespace ns_std_Func_class_Set_BSBethesdaPlatform_6 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_6(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_6

// @f4 0x14257bd80
namespace ns_std_Func_class_Set_BSBethesdaPlatform_7 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_7(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_7

// @f4 0x14257bd90
namespace ns_std_Func_class_Set_BSBethesdaPlatform_8 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_8(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_8

// @f4 0x14257bda0
namespace ns_std_Func_class_Set_BSBethesdaPlatform_9 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_9(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_9

// @f4 0x14257bdb0
namespace ns_std_Func_class_Set_BSBethesdaPlatform_10 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_10(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_10

// @f4 0x14257bdc0
namespace ns_std_Func_class_Set_BSBethesdaPlatform_11 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_11(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_11

// @f4 0x14257bdd0
namespace ns_std_Func_class_Set_BSBethesdaPlatform_12 {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform_12(Setter* self, void* value) {
    self->value18 = value;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform_12

// @f4 0x14257bde0
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform

// @f4 0x14257be10
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_2

// @f4 0x14257be40
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_3 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_3

// @f4 0x14257be70
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_4 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_4

// @f4 0x14257bea0
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_5 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_5

// @f4 0x14257bed0
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_6 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_6(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_6

// @f4 0x14257bf00
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_7 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_7(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_7

// @f4 0x14257bf30
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_8 {
struct SubordinateLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void SetDetachedState(bool detached) = 0;
};

struct SubordinateHolder : SubordinateLink {
    uint64_t field_8;
    uint64_t field_10;
    SubordinateLink* subordinate;
};

void std_Func_class_Tidy_BSBethesdaPlatform_8(SubordinateHolder* object) {
    SubordinateLink* subordinate = object->subordinate;
    if (subordinate) {
        subordinate->SetDetachedState(subordinate != object);
        object->subordinate = nullptr;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_8

// @f4 0x14257bf60
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_9 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_9(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_9

// @f4 0x14257bf90
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_10

// @f4 0x14257bfc0
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_11 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_11(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_11

// @f4 0x14257bff0
namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_12 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBethesdaPlatform_12(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBethesdaPlatform_12

// @f4 0x14257c020
namespace ns_std_Tree_Tidy_BSBethesdaPlatform {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_BSBethesdaPlatform(List* list, void** result, Node* first, Node* last);

// src: reasoned; std_Tree_erase_BSBethesdaPlatform over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void std_Tree_Tidy_BSBethesdaPlatform(List* list)
{
    void* result;
    std_Tree_erase_BSBethesdaPlatform(list, &result, list->head->next, list->head);
}
}   // namespace ns_std_Tree_Tidy_BSBethesdaPlatform

// @f4 0x14257c040
namespace ns_std_Wrap_alloc_allocate_BSBethesdaPlatform {
// std_Wrap_alloc_allocate_BSBethesdaPlatform: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_Wrap_alloc_allocate_BSBethesdaPlatform(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_allocate_BSBethesdaPlatform(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_allocate_BSBethesdaPlatform

// @f4 0x14257c0b0
namespace ns_std_allocator_allocate_BSBethesdaPlatform {
// std_allocator_allocate_BSBethesdaPlatform: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSBethesdaPlatform(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSBethesdaPlatform(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSBethesdaPlatform

// @f4 0x14257c1e0
namespace ns_std_Tree_clear_BSBethesdaPlatform {
extern "C" void std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(void* self, void* node);

struct List {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_BSBethesdaPlatform(List* self)
{
    void* node = self->head;
    std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace ns_std_Tree_clear_BSBethesdaPlatform

// @f4 0x14257c2f0
namespace ns_std_Wrap_alloc_deallocate_BSBethesdaPlatform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_BSBethesdaPlatform(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_BSBethesdaPlatform

// @f4 0x14257c330
namespace ns_std_allocator_deallocate_BSBethesdaPlatform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSBethesdaPlatform(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSBethesdaPlatform

// @f4 0x14257c3b0
namespace ns_std_Tree_erase_BSBethesdaPlatform {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(TreeNode* node);
    TreeIterator std_Tree_erase_BSBethesdaPlatform_2(TreeIterator position);
    TreeIterator std_Tree_erase_BSBethesdaPlatform(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase_BSBethesdaPlatform(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        std_Tree_Erase_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_BSBethesdaPlatform_2(first++);
    return first;
}
}   // namespace ns_std_Tree_erase_BSBethesdaPlatform

// @f4 0x14257c4b0
namespace ns_std_Tree_erase_BSBethesdaPlatform_2 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char string_118[];
extern int MemoryManager_Instance_uiinitFence;
struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};
extern Allocator MemoryManager_Instance_cbuffer;
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;};
template<class T> void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree{
 typedef EraseNode* _Nodeptr;
 EraseNode* _Myhead;size_t _Mysize;
 enum {_Red,_Black};
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }

 struct const_iterator {
  _Nodeptr _Ptr;
  const_iterator():_Ptr(0){} const_iterator(_Nodeptr p,const EraseTree*):_Ptr(p){}
  _Nodeptr _Mynode()const{return _Ptr;}
  void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{_Nodeptr p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}
 };
 struct iterator:const_iterator{iterator(_Nodeptr p,const EraseTree* t):const_iterator(p,t){}};
 iterator _Make_iter(const_iterator p)const{return iterator(p._Ptr,this);}
 void std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Nodeptr);void std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Nodeptr);
 iterator std_Tree_erase_BSBethesdaPlatform_2(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_BSBethesdaPlatform_2(const_iterator _Where)

{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))
        std::_Xout_of_range(string_118);
    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase
    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed
    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)
    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))
        _Fixnode = _Right(_Pnode);  // must stitch up right subtree
    else if (_Isnil(_Right(_Pnode)))
        _Fixnode = _Left(_Pnode);  // must stitch up left subtree
    else
    {                               // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode();  // _Pnode is successor node
        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree
    }

    if (_Pnode == _Erasednode)
    {  // at most one subtree, relink it
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode))
            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode;  // link down from root
        else if (_Left(_Fixnodeparent) == _Erasednode)
            _Left(_Fixnodeparent) = _Fixnode;  // link down to left
        else
            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node
                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node
                                        : _Max(_Fixnode);  // largest in relinked subtree
    }
    else
    {                                          // erased has two subtrees, _Pnode is successor to erased
        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up
        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))
            _Fixnodeparent = _Pnode;  // successor is next to erased
        else
        {                                      // successor further down, link in place of erased
            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up
            _Left(_Fixnodeparent) = _Fixnode;        // link fix down
            _Right(_Pnode) = _Right(_Erasednode);    // link successor down
            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode;  // link down from root
        else if (_Left(_Parent(_Erasednode)) == _Erasednode)
            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left
        else
            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up
        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it
    }

    if (_Color(_Erasednode) == _Black)
    {  // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
            if (_Fixnode == _Left(_Fixnodeparent))
            {  // fixup left subtree
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from right subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }

                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)
                {  // redden right subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange right subtree
                    if (_Color(_Right(_Pnode)) == _Black)
                    {  // rotate red up from left sub-subtree
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }
            else
            {  // fixup right subtree
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from left subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)
                {  // redden left subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange left subtree
                    if (_Color(_Left(_Pnode)) == _Black)
                    {  // rotate red up from right sub-subtree
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Lrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    std_Tree_Rrotate_Tree_node_pair_u_int64_BSPlatform_BSAsyncRequestBase_void(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(_Erasednode,false);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace ns_std_Tree_erase_BSBethesdaPlatform_2

// @f4 0x14257ca00
namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_reset

// @f4 0x14257ca40
namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_reset

// @f4 0x14257ca80
namespace ns_bnet_UniquePtr_reset_BSBethesdaPlatform {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBethesdaPlatform(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBethesdaPlatform

// @f4 0x14257cac0
namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_BSPlatform_BSTerminatedCallback_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_reset

// @f4 0x14257cb00
namespace ns_bnet_UniquePtr_bnet_BaseCallback_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_BaseCallback_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseCallback_reset

// @f4 0x142b41180
namespace ns_init_std_Error_objects_int_Iostream_object_BSBethesdaPlatform {
void atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSBethesdaPlatform

// @f4 0x142b41190
namespace ns_init_DEG_10_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_10_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_10_BSBethesdaPlatform()
{
    DEG_10_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 10.0f;
}
}   // namespace ns_init_DEG_10_BSBethesdaPlatform

// @f4 0x142b411b0
namespace ns_init_DEG_120_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_120_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_120_BSBethesdaPlatform()
{
    DEG_120_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 120.0f;
}
}   // namespace ns_init_DEG_120_BSBethesdaPlatform

// @f4 0x142b411d0
namespace ns_init_DEG_135_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_135_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_135_BSBethesdaPlatform()
{
    DEG_135_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 135.0f;
}
}   // namespace ns_init_DEG_135_BSBethesdaPlatform

// @f4 0x142b411f0
namespace ns_init_DEG_150_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_150_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_150_BSBethesdaPlatform()
{
    DEG_150_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 150.0f;
}
}   // namespace ns_init_DEG_150_BSBethesdaPlatform

// @f4 0x142b41210
namespace ns_init_DEG_15_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_15_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_15_BSBethesdaPlatform()
{
    DEG_15_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 15.0f;
}
}   // namespace ns_init_DEG_15_BSBethesdaPlatform

// @f4 0x142b41230
namespace ns_init_DEG_180_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_180_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_180_BSBethesdaPlatform()
{
    DEG_180_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 180.0f;
}
}   // namespace ns_init_DEG_180_BSBethesdaPlatform

// @f4 0x142b41250
namespace ns_init_DEG_1_BSBethesdaPlatform {
extern float DEG_TO_RAD_BSBethesdaPlatform;
extern float DEG_1_BSBethesdaPlatform;

void init_DEG_1_BSBethesdaPlatform()
{
    DEG_1_BSBethesdaPlatform = DEG_TO_RAD_BSBethesdaPlatform;
}
}   // namespace ns_init_DEG_1_BSBethesdaPlatform

// @f4 0x142b41270
namespace ns_init_DEG_270_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_270_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_270_BSBethesdaPlatform()
{
    DEG_270_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 270.0f;
}
}   // namespace ns_init_DEG_270_BSBethesdaPlatform

// @f4 0x142b41290
namespace ns_init_DEG_30_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_30_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_30_BSBethesdaPlatform()
{
    DEG_30_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 30.0f;
}
}   // namespace ns_init_DEG_30_BSBethesdaPlatform

// @f4 0x142b412b0
namespace ns_init_DEG_360_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_360_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_360_BSBethesdaPlatform()
{
    DEG_360_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 360.0f;
}
}   // namespace ns_init_DEG_360_BSBethesdaPlatform

// @f4 0x142b412d0
namespace ns_init_DEG_45_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_45_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_45_BSBethesdaPlatform()
{
    DEG_45_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 45.0f;
}
}   // namespace ns_init_DEG_45_BSBethesdaPlatform

// @f4 0x142b412f0
namespace ns_init_DEG_5_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_5_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_5_BSBethesdaPlatform()
{
    DEG_5_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 5.0f;
}
}   // namespace ns_init_DEG_5_BSBethesdaPlatform

// @f4 0x142b41310
namespace ns_init_DEG_60_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_60_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_60_BSBethesdaPlatform()
{
    DEG_60_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 60.0f;
}
}   // namespace ns_init_DEG_60_BSBethesdaPlatform

// @f4 0x142b41330
namespace ns_init_DEG_75_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_75_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_75_BSBethesdaPlatform()
{
    DEG_75_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 75.0f;
}
}   // namespace ns_init_DEG_75_BSBethesdaPlatform

// @f4 0x142b41350
namespace ns_init_DEG_90_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_90_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_90_BSBethesdaPlatform()
{
    DEG_90_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 90.0f;
}
}   // namespace ns_init_DEG_90_BSBethesdaPlatform

// @f4 0x142b41370
namespace ns_init_bEnableBNetPlatform {
// src: placeholder name init_bEnableBNetPlatform (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41370)

extern SettingT<INISettingCollection> bEnableBNetPlatform_2;
extern void atexit_bEnableBNetPlatform();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&bEnableBNetPlatform_2);
    }
};

int init_bEnableBNetPlatform()
{
    reinterpret_cast<SettingInit &>(bEnableBNetPlatform_2).SettingInit::SettingInit();
    return atexit(atexit_bEnableBNetPlatform);
}
}   // namespace ns_init_bEnableBNetPlatform

// @f4 0x142b413e0
namespace ns_init_sBNetEnvironment {
// src: placeholder name init_sBNetEnvironment (dynamic initializer for 'sBNetEnvironment', PC_PDB_2019 0x142b413e0)

extern SettingT<INISettingCollection> sBNetEnvironment_2;
extern void atexit_sBNetEnvironment();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBNetEnvironment_2);
    }
};

int init_sBNetEnvironment()
{
    reinterpret_cast<SettingInit &>(sBNetEnvironment_2).SettingInit::SettingInit();
    return atexit(atexit_sBNetEnvironment);
}
}   // namespace ns_init_sBNetEnvironment

// @f4 0x142c04140
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform

// @f4 0x142c04150
namespace ns_atexit_bEnableBNetPlatform {
// src: placeholder name atexit_bEnableBNetPlatform (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04150)

extern SettingT<INISettingCollection> bEnableBNetPlatform_2;

void atexit_bEnableBNetPlatform()
{
    bEnableBNetPlatform_2.~SettingT();
}
}   // namespace ns_atexit_bEnableBNetPlatform

// @f4 0x142c041a0
namespace ns_atexit_sBNetEnvironment {
extern SettingT<INISettingCollection> sBNetEnvironment_2;

// Atexit destructor of the INI setting sBNetEnvironment (BSBethesdaPlatform.cpp).
// src: PC_PDB_2019 0x142c041a0
void atexit_sBNetEnvironment()
{
    sBNetEnvironment_2.~SettingT();
}
}   // namespace ns_atexit_sBNetEnvironment

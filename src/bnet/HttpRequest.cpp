// Functions of bnet/HttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <cstdint>
#include <xmemory>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include <string.h>
#include <atomic>
#include <stdarg.h>
#include <cstdarg>
#include <xutility>
#include <intrin.h>
#include <algorithm>
#include <stddef.h>
#include <cstring>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x14260aed0
namespace ns_bnet_HttpRequest_ctor {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

namespace bnet_std { struct void_t {}; }

struct HttpRequest_14260ca10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14260ca10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor

// @f4 0x14260bd40
namespace ns_bnet_HttpRequest_dtor {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor

// @f4 0x14260e7e0
namespace ns_bnet_HttpRequest_GetAdditionalInfo {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo

// @f4 0x14260e810
namespace ns_bnet_HttpRequest_GetBody {
struct Object
{
    uint8_t unknown000[0x215d8];
    uint64_t unknown215d8;
    uint8_t unknown215e0[8];
    uint64_t unknown215e8;
    uint8_t unknown215f0[8];
    uint8_t unknown215f8;
};

uint64_t bnet_HttpRequest_GetBody(Object* object)
{
    uint64_t stored = object->unknown215d8;
    if (object->unknown215e8 == stored)
        return (uint64_t)&object->unknown215f8;
    return stored;
}
}   // namespace ns_bnet_HttpRequest_GetBody

// @f4 0x14260e830
namespace ns_bnet_HttpRequest_GetBodySize {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize

// @f4 0x14260e8c0
namespace ns_bnet_HttpRequest_GetOperationId {
struct Struct_8
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct Struct_22648
{
    uint8_t unknown000[0x22648];
    Struct_8* unknown22648;
};

void* bnet_HttpRequest_GetOperationId(Struct_22648* object)
{
    return object->unknown22648->unknown008;
}
}   // namespace ns_bnet_HttpRequest_GetOperationId

// @f4 0x14260e960
namespace ns_bnet_HttpRequest_GetSetupError {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError

// @f4 0x14260eac0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored

// @f4 0x14260f140
namespace ns_bnet_HttpRequest_SetAdditionalInfo {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_19(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    bnet_impl_detail_FixedString_Append_19(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo

// @f4 0x14260f210
namespace ns_bnet_HttpRequest_SetError {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_6(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    bnet_impl_UniquePtrFactory_StaticCast_6(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError

// @f4 0x14260f240
namespace ns_bnet_HttpRequest_SetOperationId {
struct Target
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x22648];
    Target* unknown22648;
};

void bnet_HttpRequest_SetOperationId(Object* object, uint64_t value)
{
    object->unknown22648->unknown008 = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId

// @f4 0x14260f3a0
namespace ns_bnet_HttpRequest_SetSetupError {
// Setter for the pointer at +0x22660.
// src: reasoned name unknown; kept as the placeholder.

struct Object {
    uint8_t unk00[0x22660];
    void* unk22660;

    void bnet_HttpRequest_SetSetupError(void* value);
};

void Object::bnet_HttpRequest_SetSetupError(void* value)
{
    unk22660 = value;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError

// @f4 0x142621a40
namespace ns_bnet_HttpRequest_ctor_2 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142623100 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
class UgcPagedContentListResult;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142623100*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_2

// @f4 0x142622410
namespace ns_bnet_HttpRequest_dtor_2 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_2

// @f4 0x1426239b0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_2 {
struct InnerData
{
    uint8_t unknown000[0x258];
    uint8_t unknown258;
};

struct OuterObject
{
    uint8_t unknown000[0x22648];
    InnerData* unknown22648;
};

uint8_t* bnet_BaseHttpRequest_GetAdditionalInfo(OuterObject* object);

uint8_t* bnet_HttpRequest_GetAdditionalInfo_2(OuterObject* object)
{
    InnerData* data = object->unknown22648;
    if (data != NULL)
        return &data->unknown258;
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_2

// @f4 0x1426239d0
namespace ns_bnet_HttpRequest_GetBody_2 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_2(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_2

// @f4 0x1426239f0
namespace ns_bnet_HttpRequest_GetBodySize_2 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_2(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_2

// @f4 0x142623a00
namespace ns_bnet_HttpRequest_GetOperationId_2 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_2(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_2

// @f4 0x142623ab0
namespace ns_bnet_HttpRequest_GetSetupError_2 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_2(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_2

// @f4 0x142623ac0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_2(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_2

// @f4 0x142623af0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_2 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x248];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_19(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_2(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown008 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown008 = 0;
    sub->unknown010 = 0;
    bnet_impl_detail_FixedString_Append_19(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_2

// @f4 0x142623b30
namespace ns_bnet_HttpRequest_SetError_2 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_22(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_2(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_22(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_2

// @f4 0x142623b70
namespace ns_bnet_HttpRequest_SetOperationId_2 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_2(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_2

// @f4 0x142623cd0
namespace ns_bnet_HttpRequest_SetSetupError_2 {
void bnet_HttpRequest_SetSetupError_2(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_2

// @f4 0x142625850
namespace ns_bnet_HttpRequest_ctor_3 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142625ff0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >, 40, 1, bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142625ff0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_3

// @f4 0x142625c20
namespace ns_bnet_HttpRequest_dtor_3 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_3

// @f4 0x142626660
namespace ns_bnet_HttpRequest_GetAdditionalInfo_3 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_3();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_3()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_3

// @f4 0x142626680
namespace ns_bnet_HttpRequest_GetBody_3 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_3(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_3

// @f4 0x1426266a0
namespace ns_bnet_HttpRequest_GetBodySize_3 {
void *bnet_HttpRequest_GetBodySize_3(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x215f0);
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_3

// @f4 0x1426266d0
namespace ns_bnet_HttpRequest_GetOperationId_3 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_3(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_3

// @f4 0x142626720
namespace ns_bnet_HttpRequest_GetSetupError_3 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_3(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_3

// @f4 0x142626760
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_3(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_3

// @f4 0x142626790
namespace ns_bnet_HttpRequest_SetAdditionalInfo_3 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_3(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_3

// @f4 0x1426267e0
namespace ns_bnet_HttpRequest_SetError_3 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_23(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_3(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_23(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_3

// @f4 0x142626820
namespace ns_bnet_HttpRequest_SetOperationId_3 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_3(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_3

// @f4 0x142626980
namespace ns_bnet_HttpRequest_SetSetupError_3 {
void bnet_HttpRequest_SetSetupError_3(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_3

// @f4 0x142627c20
namespace ns_bnet_HttpRequest_ctor_4 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426282b0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace UgcType { enum UploadStatus { kZero = 0 }; }
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UgcType::UploadStatus, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426282b0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_4

// @f4 0x142627f30
namespace ns_bnet_HttpRequest_dtor_4 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_4

// @f4 0x1426286a0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_4 {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo_4(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_4

// @f4 0x1426286c0
namespace ns_bnet_HttpRequest_GetBody_4 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_4(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_4

// @f4 0x1426286f0
namespace ns_bnet_HttpRequest_GetBodySize_4 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_4(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_4

// @f4 0x142628720
namespace ns_bnet_HttpRequest_GetOperationId_4 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_4(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_4

// @f4 0x142628730
namespace ns_bnet_HttpRequest_GetSetupError_4 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_4

// @f4 0x142628760
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_4(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_4

// @f4 0x142628980
namespace ns_bnet_HttpRequest_SetAdditionalInfo_4 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_19(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_4(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    bnet_impl_detail_FixedString_Append_19(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_4

// @f4 0x1426289c0
namespace ns_bnet_HttpRequest_SetError_4 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_24(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_4(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    bnet_impl_UniquePtrFactory_StaticCast_24(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_4

// @f4 0x142628a00
namespace ns_bnet_HttpRequest_SetOperationId_4 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_4(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_4

// @f4 0x142628b60
namespace ns_bnet_HttpRequest_SetSetupError_4 {
void bnet_HttpRequest_SetSetupError_4(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_4

// @f4 0x1426293e0
namespace ns_bnet_HttpRequest_ctor_5 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142629ce0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcContent;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142629ce0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_5

// @f4 0x142629b00
namespace ns_bnet_HttpRequest_dtor_5 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_5

// @f4 0x142629fc0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_5 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_5();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_5()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_5

// @f4 0x142629fe0
namespace ns_bnet_HttpRequest_GetBody_5 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_5(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_5

// @f4 0x14262a000
namespace ns_bnet_HttpRequest_GetBodySize_5 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_5(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_5

// @f4 0x14262a010
namespace ns_bnet_HttpRequest_GetOperationId_5 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_5(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_5

// @f4 0x14262a090
namespace ns_bnet_HttpRequest_GetSetupError_5 {
// Virtual slot 1 of bnet::UgcContentRequest / bnet::HttpRequest<...> (src: RTTI).
// Returns the request's response value stored at offset 0x22660.
struct UgcContentRequestData
{
    char reserved[0x22660];
    __int64 responseValue;
};

__int64 bnet_HttpRequest_GetSetupError_5(UgcContentRequestData* self)
{
    return self->responseValue;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_5

// @f4 0x14262a0a0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_5(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_5

// @f4 0x14262a0d0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_5 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_5(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_5

// @f4 0x14262a110
namespace ns_bnet_HttpRequest_SetError_5 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_25(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_5(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_25(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_5

// @f4 0x14262a150
namespace ns_bnet_HttpRequest_SetOperationId_5 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_5(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_5

// @f4 0x14262a2b0
namespace ns_bnet_HttpRequest_SetSetupError_5 {
void bnet_HttpRequest_SetSetupError_5(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_5

// @f4 0x14262a4b0
namespace ns_bnet_HttpRequest_ctor_6 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262ab10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcUploadDetails;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcUploadDetails>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262ab10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_6

// @f4 0x14262a770
namespace ns_bnet_HttpRequest_dtor_6 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_6

// @f4 0x14262ade0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_6 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_6();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_6()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_6

// @f4 0x14262ae00
namespace ns_bnet_HttpRequest_GetBody_6 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_6(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_6

// @f4 0x14262ae20
namespace ns_bnet_HttpRequest_GetBodySize_6 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_6(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_6

// @f4 0x14262ae40
namespace ns_bnet_HttpRequest_GetOperationId_6 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_6(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_6

// @f4 0x14262af70
namespace ns_bnet_HttpRequest_GetSetupError_6 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_6(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_6

// @f4 0x14262af90
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_6(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_6

// @f4 0x14262afa0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_6 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_6(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_6

// @f4 0x14262afe0
namespace ns_bnet_HttpRequest_SetError_6 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_26(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_6(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_26(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_6

// @f4 0x14262b020
namespace ns_bnet_HttpRequest_SetOperationId_6 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_6(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_6

// @f4 0x14262b180
namespace ns_bnet_HttpRequest_SetSetupError_6 {
void bnet_HttpRequest_SetSetupError_6(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_6

// @f4 0x14262bcb0
namespace ns_bnet_HttpRequest_ctor_7 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262cc50 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcCreationResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262cc50*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_7

// @f4 0x14262c8a0
namespace ns_bnet_HttpRequest_dtor_7 {
struct Member_14262c8a0 {
    ~Member_14262c8a0();   // 0x14260c2a0
};

struct Base_14262c8a0 {
    virtual ~Base_14262c8a0();   // 0x14260c030
};

struct HttpRequest_14262c8a0 : public Base_14262c8a0 {
    char unk08[0x215d0];
    Member_14262c8a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262c8a0();
};

// src: PDB 1.10.155
HttpRequest_14262c8a0::~HttpRequest_14262c8a0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_7

// @f4 0x14262d020
namespace ns_bnet_HttpRequest_GetAdditionalInfo_7 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_7();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_7()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_7

// @f4 0x14262d040
namespace ns_bnet_HttpRequest_GetBody_7 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_7(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_7

// @f4 0x14262d060
namespace ns_bnet_HttpRequest_GetBodySize_7 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_7(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_7

// @f4 0x14262d090
namespace ns_bnet_HttpRequest_GetOperationId_7 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_7(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_7

// @f4 0x14262d0c0
namespace ns_bnet_HttpRequest_GetSetupError_7 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_7(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_7

// @f4 0x14262d0e0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_7(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_7

// @f4 0x14262d0f0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_7 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_7(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_7

// @f4 0x14262d130
namespace ns_bnet_HttpRequest_SetError_7 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_27(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_7(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_27(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_7

// @f4 0x14262d170
namespace ns_bnet_HttpRequest_SetOperationId_7 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_7(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_7

// @f4 0x14262d2d0
namespace ns_bnet_HttpRequest_SetSetupError_7 {
void bnet_HttpRequest_SetSetupError_7(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_7

// @f4 0x14262e470
namespace ns_bnet_HttpRequest_ctor_8 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262e7e0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcContent;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262e7e0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_8

// @f4 0x14262e600
namespace ns_bnet_HttpRequest_dtor_8 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_8

// @f4 0x14262eac0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_8 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_8();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_8()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_8

// @f4 0x14262eae0
namespace ns_bnet_HttpRequest_GetBody_8 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_8(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_8

// @f4 0x14262eb00
namespace ns_bnet_HttpRequest_GetBodySize_8 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_8(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_8

// @f4 0x14262eb10
namespace ns_bnet_HttpRequest_GetOperationId_8 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_8(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_8

// @f4 0x14262eb20
namespace ns_bnet_HttpRequest_GetSetupError_8 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_8(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_8

// @f4 0x14262eb30
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_8(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_8

// @f4 0x14262eb40
namespace ns_bnet_HttpRequest_SetAdditionalInfo_8 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_8(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_8

// @f4 0x14262eb80
namespace ns_bnet_HttpRequest_SetError_8 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_28(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_8(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_28(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_8

// @f4 0x14262ebc0
namespace ns_bnet_HttpRequest_SetOperationId_8 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_8(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_8

// @f4 0x14262ed20
namespace ns_bnet_HttpRequest_SetSetupError_8 {
void bnet_HttpRequest_SetSetupError_8(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_8

// @f4 0x14262f680
namespace ns_bnet_HttpRequest_ctor_9 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262fde0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcListCategoriesResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262fde0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_9

// @f4 0x14262f980
namespace ns_bnet_HttpRequest_dtor_9 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_9

// @f4 0x1426302c0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_9 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_9();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_9()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_9

// @f4 0x1426302e0
namespace ns_bnet_HttpRequest_GetBody_9 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_9(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_9

// @f4 0x142630300
namespace ns_bnet_HttpRequest_GetBodySize_9 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_9(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_9

// @f4 0x142630310
namespace ns_bnet_HttpRequest_GetOperationId_9 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_9(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_9

// @f4 0x142630340
namespace ns_bnet_HttpRequest_GetSetupError_9 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_9(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_9

// @f4 0x142630380
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_9(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_9

// @f4 0x1426303b0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_9 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_9(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_9

// @f4 0x1426303f0
namespace ns_bnet_HttpRequest_SetError_9 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_29(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_9(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_29(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_9

// @f4 0x142630430
namespace ns_bnet_HttpRequest_SetOperationId_9 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_9(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_9

// @f4 0x142630590
namespace ns_bnet_HttpRequest_SetSetupError_9 {
void bnet_HttpRequest_SetSetupError_9(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_9

// @f4 0x142631970
namespace ns_bnet_HttpRequest_ctor_10 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142632090 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142632090*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_10

// @f4 0x142631bc0
namespace ns_bnet_HttpRequest_dtor_10 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_10

// @f4 0x142632600
namespace ns_bnet_HttpRequest_GetAdditionalInfo_10 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_10();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_10()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_10

// @f4 0x142632620
namespace ns_bnet_HttpRequest_GetBody_10 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_10(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_10

// @f4 0x142632640
namespace ns_bnet_HttpRequest_GetBodySize_10 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_10(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_10

// @f4 0x142632660
namespace ns_bnet_HttpRequest_GetOperationId_10 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_10(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_10

// @f4 0x142632690
namespace ns_bnet_HttpRequest_GetSetupError_10 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_10(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_10

// @f4 0x1426326d0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_10(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_10

// @f4 0x1426326f0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_10 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_10(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_10

// @f4 0x142632730
namespace ns_bnet_HttpRequest_SetError_10 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_30(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_10(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_30(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_10

// @f4 0x142632770
namespace ns_bnet_HttpRequest_SetOperationId_10 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_10(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_10

// @f4 0x1426328d0
namespace ns_bnet_HttpRequest_SetSetupError_10 {
void bnet_HttpRequest_SetSetupError_10(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_10

// @f4 0x142633960
namespace ns_bnet_HttpRequest_ctor_11 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142633f00 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
enum Platform { kZero = 0 };
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142633f00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_11

// @f4 0x142633b30
namespace ns_bnet_HttpRequest_dtor_11 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_11

// @f4 0x142634360
namespace ns_bnet_HttpRequest_GetAdditionalInfo_11 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_11();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_11()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_11

// @f4 0x142634380
namespace ns_bnet_HttpRequest_GetBody_11 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_11(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_11

// @f4 0x1426343a0
namespace ns_bnet_HttpRequest_GetBodySize_11 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_11(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_11

// @f4 0x1426343c0
namespace ns_bnet_HttpRequest_GetOperationId_11 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_11(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_11

// @f4 0x1426343f0
namespace ns_bnet_HttpRequest_GetSetupError_11 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_11(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_11

// @f4 0x142634420
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_11 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_11(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_11

// @f4 0x1426345c0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_11 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_11(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_11

// @f4 0x142634600
namespace ns_bnet_HttpRequest_SetError_11 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_31(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_11(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_31(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_11

// @f4 0x142634640
namespace ns_bnet_HttpRequest_SetOperationId_11 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_11(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_11

// @f4 0x1426347a0
namespace ns_bnet_HttpRequest_SetSetupError_11 {
void bnet_HttpRequest_SetSetupError_11(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_11

// @f4 0x142635770
namespace ns_bnet_HttpRequest_ctor_12 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142635e10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 8, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142635e10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_12

// @f4 0x142635950
namespace ns_bnet_HttpRequest_dtor_12 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_12

// @f4 0x1426362b0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_12 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_12();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_12()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_12

// @f4 0x1426362d0
namespace ns_bnet_HttpRequest_GetBody_12 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_12(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_12

// @f4 0x1426362f0
namespace ns_bnet_HttpRequest_GetBodySize_12 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_12(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_12

// @f4 0x142636310
namespace ns_bnet_HttpRequest_GetOperationId_12 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_12(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_12

// @f4 0x142636340
namespace ns_bnet_HttpRequest_GetSetupError_12 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_12(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_12

// @f4 0x142636370
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_12(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_12

// @f4 0x142636390
namespace ns_bnet_HttpRequest_SetAdditionalInfo_12 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_12(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_12

// @f4 0x1426363d0
namespace ns_bnet_HttpRequest_SetError_12 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_32(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_12(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_32(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_12

// @f4 0x142636410
namespace ns_bnet_HttpRequest_SetOperationId_12 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_12(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_12

// @f4 0x142636570
namespace ns_bnet_HttpRequest_SetSetupError_12 {
void bnet_HttpRequest_SetSetupError_12(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_12

// @f4 0x142637320
namespace ns_bnet_HttpRequest_ctor_13 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142637930 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcAuthor;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcAuthor, 20, 1, bnet::_impl::StdAllocator<bnet::UgcAuthor> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142637930*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_13

// @f4 0x142637570
namespace ns_bnet_HttpRequest_dtor_13 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_13

// @f4 0x142637c60
namespace ns_bnet_HttpRequest_GetAdditionalInfo_13 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_13();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_13()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_13

// @f4 0x142637c80
namespace ns_bnet_HttpRequest_GetBody_13 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_13(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_13

// @f4 0x142637ca0
namespace ns_bnet_HttpRequest_GetBodySize_13 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_13(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_13

// @f4 0x142637cc0
namespace ns_bnet_HttpRequest_GetOperationId_13 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_13(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_13

// @f4 0x142637cf0
namespace ns_bnet_HttpRequest_GetSetupError_13 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_13(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_13

// @f4 0x142637d10
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_13 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_13(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_13

// @f4 0x142637d30
namespace ns_bnet_HttpRequest_SetAdditionalInfo_13 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_13(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_13

// @f4 0x142637d70
namespace ns_bnet_HttpRequest_SetError_13 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_33(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_13(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_33(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_13

// @f4 0x142637db0
namespace ns_bnet_HttpRequest_SetOperationId_13 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_13(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_13

// @f4 0x142637f10
namespace ns_bnet_HttpRequest_SetSetupError_13 {
void bnet_HttpRequest_SetSetupError_13(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_13

// @f4 0x142638520
namespace ns_bnet_HttpRequest_ctor_14 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142638d80 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcNotification;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcNotification, 20, 1, bnet::_impl::StdAllocator<bnet::UgcNotification> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142638d80*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_14

// @f4 0x1426388c0
namespace ns_bnet_HttpRequest_dtor_14 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_14

// @f4 0x1426390a0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_14 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_14();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_14()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_14

// @f4 0x1426390c0
namespace ns_bnet_HttpRequest_GetBody_14 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_14(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_14

// @f4 0x1426390e0
namespace ns_bnet_HttpRequest_GetBodySize_14 {
struct Value;

struct Object
{
    Value* bnet_HttpRequest_GetBodySize_14() const;

    uint8_t          unk00000[0x215F0];
    Value* value; // 0x215F0
};

// Returns the value at 0x215F0.
Value* Object::bnet_HttpRequest_GetBodySize_14() const
{
    return value;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_14

// @f4 0x142639100
namespace ns_bnet_HttpRequest_GetOperationId_14 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_14(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_14

// @f4 0x142639230
namespace ns_bnet_HttpRequest_GetSetupError_14 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_14(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_14

// @f4 0x142639250
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_14 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_14(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_14

// @f4 0x142639270
namespace ns_bnet_HttpRequest_SetAdditionalInfo_14 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_14(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_14

// @f4 0x1426392b0
namespace ns_bnet_HttpRequest_SetError_14 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_34(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_14(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_34(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_14

// @f4 0x1426392f0
namespace ns_bnet_HttpRequest_SetOperationId_14 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_14(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_14

// @f4 0x142639450
namespace ns_bnet_HttpRequest_SetSetupError_14 {
void bnet_HttpRequest_SetSetupError_14(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_14

// @f4 0x14263b280
namespace ns_bnet_HttpRequest_ctor_15 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

void bnet_HttpRequest_AddUserAgentHeader(void* self, const void* globalInfo);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    bnet_HttpRequest_AddUserAgentHeader(this, globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_15

// @f4 0x14263b470
namespace ns_bnet_HttpRequest_dtor_15 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_15

// @f4 0x14263be10
namespace ns_bnet_HttpRequest_GetAdditionalInfo_15 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_15();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_15()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_15

// @f4 0x14263be30
namespace ns_bnet_HttpRequest_GetBody_15 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_15(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_15

// @f4 0x14263be50
namespace ns_bnet_HttpRequest_GetBodySize_15 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_15(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_15

// @f4 0x14263be60
namespace ns_bnet_HttpRequest_GetOperationId_15 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_15(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_15

// @f4 0x14263be70
namespace ns_bnet_HttpRequest_GetSetupError_15 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_15(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_15

// @f4 0x14263be90
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_15 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_15(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_15

// @f4 0x14263bea0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_15 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_15(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_15

// @f4 0x14263bee0
namespace ns_bnet_HttpRequest_SetError_15 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_35(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_15(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_35(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_15

// @f4 0x14263bf20
namespace ns_bnet_HttpRequest_SetOperationId_15 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_15(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_15

// @f4 0x14263c080
namespace ns_bnet_HttpRequest_SetSetupError_15 {
void bnet_HttpRequest_SetSetupError_15(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_15

// @f4 0x14263e390
namespace ns_bnet_HttpRequest_ctor_16 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14263eb00 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcReleaseNote;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UgcReleaseNote, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14263eb00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_16

// @f4 0x14263e5a0
namespace ns_bnet_HttpRequest_dtor_16 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_16

// @f4 0x14263f240
namespace ns_bnet_HttpRequest_GetAdditionalInfo_16 {
struct Inner {
    char pad00[0x578];
    char member[1];  // 578
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object* object);

// The member at +0x578 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_16(Object* object)
{
    Inner* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_16

// @f4 0x14263f260
namespace ns_bnet_HttpRequest_GetBody_16 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_16(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_16

// @f4 0x14263f280
namespace ns_bnet_HttpRequest_GetBodySize_16 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_16(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_16

// @f4 0x14263f2a0
namespace ns_bnet_HttpRequest_GetOperationId_16 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_16(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_16

// @f4 0x14263f2b0
namespace ns_bnet_HttpRequest_GetSetupError_16 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_16(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_16

// @f4 0x14263f2d0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_16(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_16

// @f4 0x14263f2e0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_16 {
void bnet_impl_detail_FixedString_Append_19(void* request);

// Resets the request slot embedded in the inner object and forwards it when no request is active.
void bnet_HttpRequest_SetAdditionalInfo_16(void* self)
{
    char* inner = *(char**)((char*)self + 0x22648);
    if (*(void**)(inner + 0x570) == nullptr) {
        char* slot = inner + 0x568;
        *(void**)(slot + 8) = nullptr;
        *(bool*)(slot + 0x10) = false;
        return bnet_impl_detail_FixedString_Append_19(slot);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_16

// @f4 0x14263f320
namespace ns_bnet_HttpRequest_SetError_16 {
uint64_t bnet_impl_UniquePtrFactory_StaticCast_36(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_16(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x348) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_36(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace ns_bnet_HttpRequest_SetError_16

// @f4 0x14263f370
namespace ns_bnet_HttpRequest_SetOperationId_16 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_16(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_16

// @f4 0x14263f4d0
namespace ns_bnet_HttpRequest_SetSetupError_16 {
void bnet_HttpRequest_SetSetupError_16(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_16

// @f4 0x14264c750
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14264cb30 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bool, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14264cb30*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor

// @f4 0x14264c950
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_dtor {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        ~HttpRequestBase_bnet_BaseHttpRequest_dtor();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();

        Buffer_bnet_impl_JsonBuilder_dtor buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_dtor

// @f4 0x14264cd20
namespace ns_bnet_HttpRequest_GetAdditionalInfo_17 {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo_17(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_17

// @f4 0x14264cd80
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBody {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBody

// @f4 0x14264cda0
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBodySize {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBodySize

// @f4 0x14264cdb0
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId

// @f4 0x14264cdc0
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetSetupError {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetSetupError

// @f4 0x14264cdd0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_17 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_17(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_17

// @f4 0x14264cde0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_17 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_19(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_17(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    bnet_impl_detail_FixedString_Append_19(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_17

// @f4 0x14264ce20
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetError {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetError

// @f4 0x14264ce60
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetOperationId {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetOperationId(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetOperationId

// @f4 0x14264cfc0
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetSetupError {
void bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetSetupError

// @f4 0x142650240
namespace ns_bnet_HttpRequest_ctor_17 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426508a0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class AccountLinkingResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426508a0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_17

// @f4 0x1426505e0
namespace ns_bnet_HttpRequest_dtor_17 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_17

// @f4 0x142650e40
namespace ns_bnet_HttpRequest_GetAdditionalInfo_18 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_18();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_18()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_18

// @f4 0x142650ec0
namespace ns_bnet_HttpRequest_GetBody_17 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_17(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_17

// @f4 0x142650ee0
namespace ns_bnet_HttpRequest_GetBodySize_17 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_17(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_17

// @f4 0x142650ef0
namespace ns_bnet_HttpRequest_GetOperationId_17 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_17(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_17

// @f4 0x142650f10
namespace ns_bnet_HttpRequest_GetSetupError_17 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_17(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_17

// @f4 0x142650f50
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_18 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_18(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_18

// @f4 0x142650f60
namespace ns_bnet_HttpRequest_SetAdditionalInfo_18 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_18(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_18

// @f4 0x142651000
namespace ns_bnet_HttpRequest_SetError_17 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_41(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_17(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_41(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_17

// @f4 0x142651040
namespace ns_bnet_HttpRequest_SetOperationId_17 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_17(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_17

// @f4 0x1426511a0
namespace ns_bnet_HttpRequest_SetSetupError_17 {
void bnet_HttpRequest_SetSetupError_17(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_17

// @f4 0x14265d9c0
namespace ns_bnet_HttpRequest_ctor_18 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14265e020 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class TwitchAccountInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::TwitchAccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14265e020*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_18

// @f4 0x14265dc90
namespace ns_bnet_HttpRequest_dtor_18 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_18

// @f4 0x14265e330
namespace ns_bnet_HttpRequest_GetAdditionalInfo_19 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_19();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_19()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_19

// @f4 0x14265e380
namespace ns_bnet_HttpRequest_GetBody_18 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_18(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_18

// @f4 0x14265e3a0
namespace ns_bnet_HttpRequest_GetBodySize_18 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_18(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_18

// @f4 0x14265e3c0
namespace ns_bnet_HttpRequest_GetOperationId_18 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_18(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_18

// @f4 0x14265e3d0
namespace ns_bnet_HttpRequest_GetSetupError_18 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_18(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_18

// @f4 0x14265e440
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_19 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_19(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_19

// @f4 0x14265e450
namespace ns_bnet_HttpRequest_SetAdditionalInfo_19 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_19(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_19

// @f4 0x14265e490
namespace ns_bnet_HttpRequest_SetError_18 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_55(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_18(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_55(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_18

// @f4 0x14265e4d0
namespace ns_bnet_HttpRequest_SetOperationId_18 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_18(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_18

// @f4 0x14265e630
namespace ns_bnet_HttpRequest_SetSetupError_18 {
void bnet_HttpRequest_SetSetupError_18(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_18

// @f4 0x14265f410
namespace ns_bnet_HttpRequest_ctor_19 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14265fb00 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class SessionValidateResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::SessionValidateResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14265fb00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_19

// @f4 0x14265f740
namespace ns_bnet_HttpRequest_dtor_19 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_19

// @f4 0x14265fe20
namespace ns_bnet_HttpRequest_GetAdditionalInfo_20 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_20();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_20()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_20

// @f4 0x14265fe40
namespace ns_bnet_HttpRequest_GetBody_19 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_19(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_19

// @f4 0x14265fe60
namespace ns_bnet_HttpRequest_GetBodySize_19 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_19(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_19

// @f4 0x14265fe80
namespace ns_bnet_HttpRequest_GetOperationId_19 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_19(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_19

// @f4 0x14265fe90
namespace ns_bnet_HttpRequest_GetSetupError_19 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_19(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_19

// @f4 0x14265feb0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_20 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_20(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_20

// @f4 0x14265fec0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_20 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_20(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_20

// @f4 0x14265ff00
namespace ns_bnet_HttpRequest_SetError_19 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_56(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_19(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_56(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_19

// @f4 0x14265ff40
namespace ns_bnet_HttpRequest_SetOperationId_19 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_19(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_19

// @f4 0x1426600a0
namespace ns_bnet_HttpRequest_SetSetupError_19 {
void bnet_HttpRequest_SetSetupError_19(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_19

// @f4 0x1426603d0
namespace ns_bnet_HttpRequest_ctor_20 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142660960 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class AccountInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142660960*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_20

// @f4 0x1426605d0
namespace ns_bnet_HttpRequest_dtor_20 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_20

// @f4 0x142660c30
namespace ns_bnet_HttpRequest_GetAdditionalInfo_21 {
struct Callback142660c30 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest142660c30 {
    char pad00000[0x22648];
    Callback142660c30* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo_21();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest142660c30::bnet_HttpRequest_GetAdditionalInfo_21()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_21

// @f4 0x142660c80
namespace ns_bnet_HttpRequest_GetBody_20 {
// A large object that keeps its payload either in the heap block it points at or in its own inline area.
// src: reasoned name
struct BigBuffer {
    char pad00000[0x215d8];
    void* data;            // 0x215d8
    char pad215e0[8];
    void* inlineMark;      // 0x215e8
    char pad215f0[8];
    char inlineStorage[1]; // 0x215f8
};

// Returns the inline area while the object still points at the marker, otherwise the heap block.
// src: reasoned name
void* BigBuffer_GetData(BigBuffer* self)
{
    void* data = self->data;
    if (self->inlineMark == data)
        return self->inlineStorage;
    return data;
}
}   // namespace ns_bnet_HttpRequest_GetBody_20

// @f4 0x142660ca0
namespace ns_bnet_HttpRequest_GetBodySize_20 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_20(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_20

// @f4 0x142660cc0
namespace ns_bnet_HttpRequest_GetOperationId_20 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_20(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_20

// @f4 0x142660cd0
namespace ns_bnet_HttpRequest_GetSetupError_20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_20(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_20

// @f4 0x142660cf0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_21 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_21(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_21

// @f4 0x142660d00
namespace ns_bnet_HttpRequest_SetAdditionalInfo_21 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_21(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_21

// @f4 0x142660d40
namespace ns_bnet_HttpRequest_SetError_20 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_57(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_20(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_57(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_20

// @f4 0x142660d80
namespace ns_bnet_HttpRequest_SetOperationId_20 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_20(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_20

// @f4 0x142660ee0
namespace ns_bnet_HttpRequest_SetSetupError_20 {
void bnet_HttpRequest_SetSetupError_20(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_20

// @f4 0x142664e80
namespace ns_bnet_HttpRequest_ctor_21 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142665ad0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class ExternalIdAccountInfo;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::ExternalIdAccountInfo, 4, 1, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142665ad0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_21

// @f4 0x1426654a0
namespace ns_bnet_HttpRequest_dtor_21 {
extern void bnet_BaseHttpRequest_dtor(void* self);
extern void bnet_impl_JsonBuilder_dtor(void* member);

struct __declspec(novtable) HttpRequestBase {
    virtual void vfn0();
    ~HttpRequestBase() {
        bnet_BaseHttpRequest_dtor(this);
    }
    uint8_t pad08[0x215d0];
};

struct HttpRequestMember {
    ~HttpRequestMember() {
        bnet_impl_JsonBuilder_dtor(this);
    }
    uint8_t pad00[0x1070];
};

namespace bnet {
class ExternalIdAccountInfo;
class HttpResponseInfo;

namespace _impl {
template <typename T>
class StdAllocator {};

template <typename T, int N, int M, typename Alloc>
class FixedVector {};
} // namespace _impl

template <typename T>
class UniquePtr {};

template <typename T1, typename T2>
class Callback {};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    void* callbackCtx;
    void (*callbackDestroy)(void*);

    virtual ~HttpRequest();
};
} // namespace bnet

// src: RTTI (vtable at 0x1426654b6)
template <>
bnet::HttpRequest<
    bnet::Callback<
        bnet::UniquePtr<
            bnet::_impl::FixedVector<
                bnet::ExternalIdAccountInfo,
                4,
                1,
                bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>
            >
        >,
        bnet::HttpResponseInfo
    >
>::~HttpRequest() {
    if (callbackDestroy != 0) {
        callbackDestroy(callbackCtx);
    }
    callbackCtx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_21

// @f4 0x142666420
namespace ns_bnet_HttpRequest_GetAdditionalInfo_22 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_22();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_22()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_22

// @f4 0x142666440
namespace ns_bnet_HttpRequest_GetBody_21 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_20(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_21

// @f4 0x142666460
namespace ns_bnet_HttpRequest_GetBodySize_21 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_21(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_21

// @f4 0x142666490
namespace ns_bnet_HttpRequest_GetOperationId_21 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_21(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_21

// @f4 0x1426664e0
namespace ns_bnet_HttpRequest_GetSetupError_21 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_21(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_21

// @f4 0x142666520
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_22 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_22(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_22

// @f4 0x142666580
namespace ns_bnet_HttpRequest_SetAdditionalInfo_22 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_22(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_22

// @f4 0x1426665c0
namespace ns_bnet_HttpRequest_SetError_21 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_59(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_21(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_59(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_21

// @f4 0x142666600
namespace ns_bnet_HttpRequest_SetOperationId_21 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_21(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_21

// @f4 0x142666760
namespace ns_bnet_HttpRequest_SetSetupError_21 {
void bnet_HttpRequest_SetSetupError_21(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_21

// @f4 0x142667a20
namespace ns_bnet_HttpRequest_ctor_22 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426680d0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426680d0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_22

// @f4 0x142667dd0
namespace ns_bnet_HttpRequest_dtor_22 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_22

// @f4 0x142668300
namespace ns_bnet_HttpRequest_GetAdditionalInfo_23 {
struct TargetObject
{
    uint8_t unk00[0x22648];
    void* unk_22648;
};

struct SubObject
{
    uint8_t unk00[0xa38];
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(TargetObject* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo_23(TargetObject* self)
{
    void* ptr = self->unk_22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xa38);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_23

// @f4 0x142668320
namespace ns_bnet_HttpRequest_GetBody_22 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_21(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_22

// @f4 0x142668340
namespace ns_bnet_HttpRequest_GetBodySize_22 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_22(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_22

// @f4 0x142668360
namespace ns_bnet_HttpRequest_GetOperationId_22 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_22(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_22

// @f4 0x142668370
namespace ns_bnet_HttpRequest_GetSetupError_22 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_22(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_22

// @f4 0x142668390
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_23 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_23(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_23

// @f4 0x1426683a0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_23 {
extern "C" void bnet_impl_detail_FixedString_Append_19(void* self);

struct Cls {
    uint8_t unk00[0x22648];
    uint8_t* unk22648;
};

extern "C" void bnet_HttpRequest_SetAdditionalInfo_23(Cls* self)
{
    uint8_t* rcx = self->unk22648;
    if (*reinterpret_cast<uint64_t*>(rcx + 0xa30) != 0) {
        return;
    }
    rcx += 0xa28;
    *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    *reinterpret_cast<uint8_t*>(rcx + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(rcx);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_23

// @f4 0x1426683e0
namespace ns_bnet_HttpRequest_SetError_22 {
uint64_t bnet_impl_UniquePtrFactory_StaticCast_60(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_22(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x808) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_60(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace ns_bnet_HttpRequest_SetError_22

// @f4 0x142668430
namespace ns_bnet_HttpRequest_SetOperationId_22 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_22(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_22

// @f4 0x142668590
namespace ns_bnet_HttpRequest_SetSetupError_22 {
void bnet_HttpRequest_SetSetupError_22(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_22

// @f4 0x142670610
namespace ns_bnet_HttpRequest_ctor_23 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142671510 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace Entitlements { class Item; }
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142671510*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_23

// @f4 0x142670d70
namespace ns_bnet_HttpRequest_dtor_23 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_23

// @f4 0x142671b80
namespace ns_bnet_HttpRequest_GetAdditionalInfo_24 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_24();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_24()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_24

// @f4 0x142671ba0
namespace ns_bnet_HttpRequest_GetBody_23 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_22(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_23

// @f4 0x142671bc0
namespace ns_bnet_HttpRequest_GetBodySize_23 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_23(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_23

// @f4 0x142671bd0
namespace ns_bnet_HttpRequest_GetOperationId_23 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_23(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_23

// @f4 0x142671c20
namespace ns_bnet_HttpRequest_GetSetupError_23 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_23(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_23

// @f4 0x142671c30
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_24 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_24(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_24

// @f4 0x142671c80
namespace ns_bnet_HttpRequest_SetAdditionalInfo_24 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_24(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_24

// @f4 0x142671cc0
namespace ns_bnet_HttpRequest_SetError_23 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_72(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_23(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_72(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_23

// @f4 0x142671d00
namespace ns_bnet_HttpRequest_SetOperationId_23 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_23(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_23

// @f4 0x142671e60
namespace ns_bnet_HttpRequest_SetSetupError_23 {
void bnet_HttpRequest_SetSetupError_23(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_23

// @f4 0x142672640
namespace ns_bnet_HttpRequest_ctor_24 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142672640;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec_142672640* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec_142672640* self, const char* const* val);

struct SmallVec_142672640 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142672640 {
    uint8_t unk00[0x18];
    ~CbSlot_142672640();
};

struct CbBase_142672640 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142672640 Clone() const;
};

struct Member215d8_142672640;
void bnet_impl_JsonBuilder_ctor_void(Member215d8_142672640* self);
struct Member215d8_142672640 {
    uint8_t unk00[0x1070];
    Member215d8_142672640() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8_142672640();
};

struct HttpRequestBase_142672640;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142672640* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142672640 {
    virtual ~HttpRequestBase_142672640();
    uint8_t unk08[0x1158];
    SmallVec_142672640 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142672640(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142673b20 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace Entitlements { class ConsumeResponse; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142672640 {
public:
    Member215d8_142672640 m_215d8;
    CbSlot_142672640 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::Entitlements::ConsumeResponse, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7)
    : HttpRequestBase_142672640(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142673b20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_24

// @f4 0x142672cd0
namespace ns_bnet_HttpRequest_dtor_24 {
struct Member_142672cd0 {
    ~Member_142672cd0();   // 0x14260c2a0
};

struct Base_142672cd0 {
    virtual ~Base_142672cd0();   // 0x14260c030
};

struct HttpRequest_142672cd0 : public Base_142672cd0 {
    char unk08[0x215d0];
    Member_142672cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142672cd0();
};

// src: PDB 1.10.155
HttpRequest_142672cd0::~HttpRequest_142672cd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_24

// @f4 0x142674190
namespace ns_bnet_HttpRequest_GetAdditionalInfo_25 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(void* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo_25(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xA08);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_25

// @f4 0x1426741b0
namespace ns_bnet_HttpRequest_GetBody_24 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_23(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_24

// @f4 0x1426741d0
namespace ns_bnet_HttpRequest_GetBodySize_24 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_24(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_24

// @f4 0x1426741f0
namespace ns_bnet_HttpRequest_GetOperationId_24 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_24(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_24

// @f4 0x142674200
namespace ns_bnet_HttpRequest_GetSetupError_24 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_24(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_24

// @f4 0x142674220
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_25 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_25(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_25

// @f4 0x142674260
namespace ns_bnet_HttpRequest_SetAdditionalInfo_25 {
// name: vtable bnet::Entitlements::ConsumeRequest slot 6

void bnet_impl_detail_FixedString_Append_19(void* sub);

// src: reasoned name (clears a sub-object of the manager stored at this+0x22648, then tail-calls its reset)
void ConsumeRequest_ResetResponse(void* self)
{
    char* manager = *(char**)((char*)self + 0x22648);
    if (*(void**)(manager + 0xa00) != 0)
        return;
    char* sub = manager + 0x9f8;
    *(void**)(sub + 8) = 0;
    *(uint8_t*)(sub + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_25

// @f4 0x1426742a0
namespace ns_bnet_HttpRequest_SetError_24 {
uint64_t bnet_impl_UniquePtrFactory_StaticCast_73(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_24(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x7d8) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_73(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace ns_bnet_HttpRequest_SetError_24

// @f4 0x1426742f0
namespace ns_bnet_HttpRequest_SetOperationId_24 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_24(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_24

// @f4 0x142674450
namespace ns_bnet_HttpRequest_SetSetupError_24 {
void bnet_HttpRequest_SetSetupError_24(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_24

// @f4 0x142684db0
namespace ns_bnet_HttpRequest_ctor_25 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142685350 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; }; };
extern const void* bnet_HttpRequest_vftable_2;
struct VtStore { VtStore(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase, public VtStore {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::Balance>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , VtStore(this, &bnet_HttpRequest_vftable_2)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142685350*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_25

// @f4 0x1426850f0
namespace ns_bnet_HttpRequest_dtor_25 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_25

// @f4 0x142685770
namespace ns_bnet_HttpRequest_GetAdditionalInfo_26 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_26();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_26()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_26

// @f4 0x142685790
namespace ns_bnet_HttpRequest_GetBody_25 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_24(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_25

// @f4 0x1426857b0
namespace ns_bnet_HttpRequest_GetBodySize_25 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_25(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_25

// @f4 0x1426857c0
namespace ns_bnet_HttpRequest_GetOperationId_25 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_25(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_25

// @f4 0x1426857d0
namespace ns_bnet_HttpRequest_GetSetupError_25 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_25(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_25

// @f4 0x1426857e0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_26 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_26(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_26

// @f4 0x1426857f0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_26 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_25(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_26

// @f4 0x142685830
namespace ns_bnet_HttpRequest_SetError_25 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_74(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_25(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_74(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_25

// @f4 0x142685870
namespace ns_bnet_HttpRequest_SetOperationId_25 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_25(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_25

// @f4 0x1426859d0
namespace ns_bnet_HttpRequest_SetSetupError_25 {
void bnet_HttpRequest_SetSetupError_25(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_25

// @f4 0x142685de0
namespace ns_bnet_HttpRequest_ctor_26 {
// HttpRequest<Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo>> vftable
extern const unsigned char bnet_HttpRequest_vftable_3[];
// "application/json" in wide characters
extern const unsigned char bnet_MediaTypes_APPLICATION_JSON[];

// bnet::BaseHttpRequest::BaseHttpRequest(bnet::GlobalInfo&, bnet::BNetServer, char*, bnet::HttpMethod, bool)
// src: PDB 1.10.155
void bnet_BaseHttpRequest_ctor(void* self, void* info, int server, char* url, int method, bool flag);
// bnet::BaseHttpRequest::~BaseHttpRequest()
// src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::JsonBuilder()
// src: PDB 1.10.155
void bnet_impl_JsonBuilder_ctor_void(void* builder);
// bnet::_impl::JsonBuilder::~JsonBuilder()
// src: PDB 1.10.155
void bnet_impl_JsonBuilder_dtor(void* builder);
// bnet::_impl::FixedVector<wchar_t*,3,1,StdAllocator<wchar_t*>>::CopyStaticToDynamic(unsigned __int64)
// src: PDB 1.10.155
void bnet_impl_FixedVector_CopyStaticToDynamic_8(void* values, unsigned __int64 newCapacity);
// std::vector<wchar_t*,bnet::_impl::StdAllocator<wchar_t*>>::push_back(wchar_t*&)
// src: PDB 1.10.155
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(void* values, wchar_t* const* value);
// bnet::HttpRequest<...>::AddUserAgentHeader(bnet::GlobalInfo&)
// src: PDB 1.10.155
void bnet_HttpRequest_AddUserAgentHeader_2(void* self, void* info);
// bnet::Callback<...>::~Callback()
// src: PDB 1.10.155
void bnet_UniquePtr_dtor_BSCreationClubManager_3(void* callback);

namespace bnet {

// bnet::GlobalInfo  // src: PDB 1.10.155
class GlobalInfo;

// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>  // src: PDB 1.10.155
// Keeps up to three pointers inline and switches to a heap vector beyond that.
class HeaderList
{
public:
    void push_back(wchar_t* const& value)
    {
        if (m_begin != m_end)
        {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        unsigned __int64 newSize = m_size + 1;
        if (newSize > 3)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_8(this, newSize);
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        wchar_t** slot = &m_staticData[newSize - 1];
        if (slot != nullptr)
            *slot = value;
        ++m_size;
    }

private:
    wchar_t** m_begin;          // 0x00  heap storage, first element
    wchar_t** m_end;            // 0x08  heap storage, last element
    wchar_t** m_endAllocated;   // 0x10  heap storage end
    unsigned __int64 m_size;    // 0x18  element count
    wchar_t* m_staticData[3];   // 0x20  inline storage
};

// bnet::_impl::JsonBuilder  // src: PDB 1.10.155
class JsonBuilder
{
public:
    JsonBuilder() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~JsonBuilder() { bnet_impl_JsonBuilder_dtor(this); }

private:
    unsigned char m_builder[0x1070];
};

class CallbackSlot;

// The callback object handed to the request; it is copied into the request through its own vtable.
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>
// src: PDB 1.10.155
class CallbackSource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void CopyTo(CallbackSlot& destination);   // slot 4, offset 0x20
};

// The callback pair the request keeps.  // src: reasoned
class CallbackSlot
{
public:
    ~CallbackSlot() { bnet_UniquePtr_dtor_BSCreationClubManager_3(this); }

    void* m_argument;   // 0x00
    void* m_function;   // 0x08
    void* m_owner;      // 0x10
};

// Installs the completed object's vftable at its construction point.
// src: reasoned
struct VftableInstaller
{
    explicit VftableInstaller(void* object, const unsigned char* vftable)
    {
        *(const unsigned char**)object = vftable;
    }
};

// bnet::BaseHttpRequest  // src: PDB 1.10.155
class BaseHttpRequest
{
public:
    BaseHttpRequest(GlobalInfo& info, int server, char* url, int method, bool flag)
    {
        bnet_BaseHttpRequest_ctor(this, &info, server, url, method, flag);
    }
    ~BaseHttpRequest() { bnet_BaseHttpRequest_dtor(this); }

    const unsigned char* m_vftable;          // 0x0000
    unsigned char m_request[0x1160 - 0x08];  // 0x0008  request state owned by the base class
    HeaderList m_headers;                    // 0x1160
    unsigned char m_transport[0x215d8 - 0x1198];   // 0x1198  transport state owned by the base class
};

// bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>>
// src: PDB 1.10.155
class HttpRequest : public BaseHttpRequest, private VftableInstaller
{
public:
    HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback, bool flag);

    JsonBuilder m_json;          // 0x215d8
    CallbackSlot m_callback;     // 0x22648
    __int64 m_responseValue;     // 0x22660
};

// src: PDB 1.10.155
HttpRequest::HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback,
                         bool flag)
    : BaseHttpRequest(info, server, url, method, flag)
    , VftableInstaller(this, bnet_HttpRequest_vftable_3)
    , m_json()
    , m_callback()
{
    callback.CopyTo(m_callback);
    __nop();
    m_responseValue = 0;
    bnet_HttpRequest_AddUserAgentHeader_2(this, &info);

    m_headers.push_back(reinterpret_cast<wchar_t*>(const_cast<unsigned char*>(bnet_MediaTypes_APPLICATION_JSON)));
}

}   // namespace bnet
}   // namespace ns_bnet_HttpRequest_ctor_26

// @f4 0x142686150
namespace ns_bnet_HttpRequest_dtor_26 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_26

// @f4 0x142686770
namespace ns_bnet_HttpRequest_GetAdditionalInfo_27 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_27();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_27()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_27

// @f4 0x142686790
namespace ns_bnet_HttpRequest_GetBody_26 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_25(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_26

// @f4 0x1426867b0
namespace ns_bnet_HttpRequest_GetBodySize_26 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_26(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_26

// @f4 0x1426867c0
namespace ns_bnet_HttpRequest_GetOperationId_26 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_26(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_26

// @f4 0x1426867d0
namespace ns_bnet_HttpRequest_GetSetupError_26 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_26(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_26

// @f4 0x1426867e0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_27 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_27(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_27

// @f4 0x142686810
namespace ns_bnet_HttpRequest_SetAdditionalInfo_27 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_26(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_27

// @f4 0x142686850
namespace ns_bnet_HttpRequest_SetError_26 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_75(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_26(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_75(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_26

// @f4 0x142686890
namespace ns_bnet_HttpRequest_SetOperationId_26 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_26(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_26

// @f4 0x1426869f0
namespace ns_bnet_HttpRequest_SetSetupError_26 {
void bnet_HttpRequest_SetSetupError_26(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_26

// @f4 0x14268b3b0
namespace ns_bnet_HttpRequest_ctor_27 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14268c3f0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; }; };
extern const void* bnet_HttpRequest_vftable_4;
struct VtStore { VtStore(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase, public VtStore {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Catalog::Item>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , VtStore(this, &bnet_HttpRequest_vftable_4)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14268c3f0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_27

// @f4 0x14268be60
namespace ns_bnet_HttpRequest_dtor_27 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_27

// @f4 0x14268ca10
namespace ns_bnet_HttpRequest_GetAdditionalInfo_28 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_28();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_28()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_28

// @f4 0x14268ca30
namespace ns_bnet_HttpRequest_GetBody_27 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_26(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_27

// @f4 0x14268ca50
namespace ns_bnet_HttpRequest_GetBodySize_27 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_27(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_27

// @f4 0x14268ca70
namespace ns_bnet_HttpRequest_GetOperationId_27 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_27(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_27

// @f4 0x14268caf0
namespace ns_bnet_HttpRequest_GetSetupError_27 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_27(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_27

// @f4 0x14268cb20
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_28 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_28(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_28

// @f4 0x14268cb60
namespace ns_bnet_HttpRequest_SetAdditionalInfo_28 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_27(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_28

// @f4 0x14268cba0
namespace ns_bnet_HttpRequest_SetError_27 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_78(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_27(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_78(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_27

// @f4 0x14268cbe0
namespace ns_bnet_HttpRequest_SetOperationId_27 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_27(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_27

// @f4 0x14268cd40
namespace ns_bnet_HttpRequest_SetSetupError_27 {
void bnet_HttpRequest_SetSetupError_27(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_27

// @f4 0x14268e910
namespace ns_bnet_HttpRequest_ctor_28 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142690e70 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; class ListItemsResult; }; };
extern const void* bnet_HttpRequest_vftable_5;
struct VtStore { VtStore(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase, public VtStore {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::CCS::Catalog::ListItemsResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , VtStore(this, &bnet_HttpRequest_vftable_5)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142690e70*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_28

// @f4 0x14268f700
namespace ns_bnet_HttpRequest_dtor_28 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_28

// @f4 0x1426916c0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_29 {
struct Inner {
    char pad00[0x268];
    char member[1];  // 268
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object* object);

// The member at +0x268 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_29(Object* object)
{
    Inner* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_29

// @f4 0x1426916e0
namespace ns_bnet_HttpRequest_GetBody_28 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_27(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_28

// @f4 0x142691700
namespace ns_bnet_HttpRequest_GetBodySize_28 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_28(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_28

// @f4 0x142691740
namespace ns_bnet_HttpRequest_GetOperationId_28 {
void *bnet_HttpRequest_GetOperationId_28(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x22648);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 8);
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_28

// @f4 0x142691760
namespace ns_bnet_HttpRequest_GetSetupError_28 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_28(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_28

// @f4 0x142691790
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_29 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_29(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_29

// @f4 0x1426917d0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_29 {
// name: vtable bnet::VCCS::Catalog::ListItemsRequest slot 6

void bnet_impl_detail_FixedString_Append_19(void* list);

// src: reasoned name (clears a list on the manager and hands it to the reset routine)
void ListItemsRequest_ResetResponse(void* manager)
{
    char* owner = *(char**)((char*)manager + 0x22648);
    if (*(void**)(owner + 0x260) != 0)
        return;
    char* list = owner + 0x258;
    *(void**)(list + 8) = 0;
    *(uint8_t*)(list + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(list);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_29

// @f4 0x142691810
namespace ns_bnet_HttpRequest_SetError_28 {
uint64_t bnet_impl_UniquePtrFactory_StaticCast_79(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_28(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x38) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_79(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace ns_bnet_HttpRequest_SetError_28

// @f4 0x142691850
namespace ns_bnet_HttpRequest_SetOperationId_28 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_28(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_28

// @f4 0x1426919b0
namespace ns_bnet_HttpRequest_SetSetupError_28 {
void bnet_HttpRequest_SetSetupError_28(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0x22660) = value;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_28

// @f4 0x142693070
namespace ns_bnet_HttpRequest_ctor_29 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142693ca0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace CMS { class Message; }
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142693ca0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_29

// @f4 0x142693830
namespace ns_bnet_HttpRequest_dtor_29 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_29

// @f4 0x1426941a0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_30 {
struct Callback1426941a0 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest1426941a0 {
    char pad00000[0x22648];
    Callback1426941a0* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo_30();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest1426941a0::bnet_HttpRequest_GetAdditionalInfo_30()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_30

// @f4 0x1426941c0
namespace ns_bnet_HttpRequest_GetBody_29 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_28(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_29

// @f4 0x1426941e0
namespace ns_bnet_HttpRequest_GetBodySize_29 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_29(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_29

// @f4 0x142694200
namespace ns_bnet_HttpRequest_GetOperationId_29 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_29(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_29

// @f4 0x142694230
namespace ns_bnet_HttpRequest_GetSetupError_29 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_29(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_29

// @f4 0x142694260
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_30 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_30(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_30

// @f4 0x142694280
namespace ns_bnet_HttpRequest_SetAdditionalInfo_30 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_28(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_30

// @f4 0x1426942c0
namespace ns_bnet_HttpRequest_SetError_29 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_80(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_29(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_80(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_29

// @f4 0x142694300
namespace ns_bnet_HttpRequest_SetOperationId_29 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_29(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_29

// @f4 0x142694460
namespace ns_bnet_HttpRequest_SetSetupError_29 {
void bnet_HttpRequest_SetSetupError_29(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_29

// @f4 0x142695620
namespace ns_bnet_HttpRequest_ctor_30 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142695cb0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace Status { class ExtServerStatusResult; }
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142695cb0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_30

// @f4 0x1426959d0
namespace ns_bnet_HttpRequest_dtor_30 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_30

// @f4 0x142696530
namespace ns_bnet_HttpRequest_GetAdditionalInfo_31 {
struct Callback142696530 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest142696530 {
    char pad00000[0x22648];
    Callback142696530* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo_31();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest142696530::bnet_HttpRequest_GetAdditionalInfo_31()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_31

// @f4 0x142696550
namespace ns_bnet_HttpRequest_GetBody_30 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_29(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_30

// @f4 0x142696570
namespace ns_bnet_HttpRequest_GetBodySize_30 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_30(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_30

// @f4 0x142696590
namespace ns_bnet_HttpRequest_GetOperationId_30 {
// Callback payload held by the HTTP request; the returned pointer lives at offset 8.
struct ExtServerStatusCallback
{
    void* pad;
    void* result;
};

// Object whose layout supplies the callback pointer at offset 0x22648.
struct ExtServerStatusRequest
{
    char pad[0x22648];
    ExtServerStatusCallback* callback;
};

// Virtual slot 7 of HttpRequest<Callback<UniquePtr<ExtServerStatusResult>>, HttpResponseInfo>.  // src: RTTI
void* bnet_HttpRequest_GetOperationId_30(ExtServerStatusRequest* request)
{
    return request->callback->result;
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_30

// @f4 0x1426965b0
namespace ns_bnet_HttpRequest_GetSetupError_30 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_30(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_30

// @f4 0x1426965d0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_31 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_31(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_31

// @f4 0x142696650
namespace ns_bnet_HttpRequest_SetAdditionalInfo_31 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_29(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_31

// @f4 0x142696690
namespace ns_bnet_HttpRequest_SetError_30 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_81(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_30(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_81(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_30

// @f4 0x1426966d0
namespace ns_bnet_HttpRequest_SetOperationId_30 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_30(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_30

// @f4 0x142696830
namespace ns_bnet_HttpRequest_SetSetupError_30 {
void bnet_HttpRequest_SetSetupError_30(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_30

// @f4 0x142697a10
namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_ctor {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142697e20 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<uint64_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142697e20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_ctor

// @f4 0x142697c40
namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor

// @f4 0x142698020
namespace ns_bnet_HttpRequest_GetAdditionalInfo_32 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(void* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo_32(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0x250);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_32

// @f4 0x142698040
namespace ns_bnet_HttpRequest_GetBody_31 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_30(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_31

// @f4 0x142698060
namespace ns_bnet_HttpRequest_GetBodySize_31 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_31(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_31

// @f4 0x142698080
namespace ns_bnet_HttpRequest_GetOperationId_31 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_31(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_31

// @f4 0x142698090
namespace ns_bnet_HttpRequest_GetSetupError_31 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_31(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_31

// @f4 0x1426980a0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_32 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_32(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_32

// @f4 0x1426980b0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_32 {
struct Buffer {
    void* begin;  // 00
    void* data;   // 08
    bool flag;    // 10
};
struct Inner {
    char pad00[0x240];
    Buffer buffer;  // 240
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void bnet_impl_detail_FixedString_Append_19(Buffer* buffer);

// Sets up the inner object's buffer at +0x240 when it has no data yet.
void bnet_HttpRequest_SetAdditionalInfo_30(Object* object)
{
    Inner* inner = object->inner;
    if (!inner->buffer.data) {
        Buffer* buffer = &inner->buffer;
        buffer->data = 0;
        buffer->flag = false;
        bnet_impl_detail_FixedString_Append_19(buffer);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_32

// @f4 0x1426980f0
namespace ns_bnet_HttpRequest_SetError_31 {
uint64_t bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_u_int64_bnet_HttpResponseInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_31(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x20) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_u_int64_bnet_HttpResponseInfo(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace ns_bnet_HttpRequest_SetError_31

// @f4 0x142698130
namespace ns_bnet_HttpRequest_SetOperationId_31 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_31(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_31

// @f4 0x142698290
namespace ns_bnet_HttpRequest_SetSetupError_31 {
void bnet_HttpRequest_SetSetupError_31(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_31

// @f4 0x14269a500
namespace ns_bnet_HttpRequest_ctor_31 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14269af80 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class CdpFileInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14269af80*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_31

// @f4 0x14269aaa0
namespace ns_bnet_HttpRequest_dtor_31 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_31

// @f4 0x14269ba30
namespace ns_bnet_HttpRequest_GetAdditionalInfo_33 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_33();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_33()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_33

// @f4 0x14269ba50
namespace ns_bnet_HttpRequest_GetBody_32 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_31(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_32

// @f4 0x14269ba70
namespace ns_bnet_HttpRequest_GetBodySize_32 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_32(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_32

// @f4 0x14269bb80
namespace ns_bnet_HttpRequest_GetOperationId_32 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_32(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_32

// @f4 0x14269bbc0
namespace ns_bnet_HttpRequest_GetSetupError_32 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_32(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_32

// @f4 0x14269bbf0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_33 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_33(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_33

// @f4 0x14269bc10
namespace ns_bnet_HttpRequest_SetAdditionalInfo_33 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_31(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_33

// @f4 0x14269bc50
namespace ns_bnet_HttpRequest_SetError_32 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_82(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_32(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_82(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_32

// @f4 0x14269bc90
namespace ns_bnet_HttpRequest_SetOperationId_32 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_32(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_32

// @f4 0x14269bdf0
namespace ns_bnet_HttpRequest_SetSetupError_32 {
void bnet_HttpRequest_SetSetupError_32(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_32

// @f4 0x14269cf00
namespace ns_bnet_HttpRequest_ctor_32 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_8(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_8(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor_void(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor_void(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14269d520 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class CdpKeyResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14269d520*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_32

// @f4 0x14269d280
namespace ns_bnet_HttpRequest_dtor_32 {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_32

// @f4 0x14269dcd0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_34 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_34();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_34()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_34

// @f4 0x14269dcf0
namespace ns_bnet_HttpRequest_GetBody_33 {
struct Owner {
    char pad00[0x215d8];
    void* value;
    char padE0[8];
    void* other;
    char padF0[8];
    void* result;
};

void* bnet_HttpRequest_GetBody_32(Owner* self)
{
    void* p = self->value;
    if (self->other == p)
        return &self->result;
    return p;
}
}   // namespace ns_bnet_HttpRequest_GetBody_33

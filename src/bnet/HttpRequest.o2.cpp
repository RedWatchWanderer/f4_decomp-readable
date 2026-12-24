// Functions of bnet/HttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <stdint.h>
#include <vector>
#include <intrin.h>
#include <stdarg.h>
#include <cstdint>
#include <string.h>
#include <cstdarg>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x14269dd10
namespace ns_bnet_HttpRequest_GetBodySize_33 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_33(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_33

// @f4 0x14269de10
namespace ns_bnet_HttpRequest_GetOperationId_33 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_33(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_33

// @f4 0x14269de40
namespace ns_bnet_HttpRequest_GetSetupError_33 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_33(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_33

// @f4 0x14269de70
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_34 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_34(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_34

// @f4 0x14269de90
namespace ns_bnet_HttpRequest_SetAdditionalInfo_34 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_32(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_34

// @f4 0x14269ded0
namespace ns_bnet_HttpRequest_SetError_33 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_83(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_33(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_83(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_33

// @f4 0x14269df10
namespace ns_bnet_HttpRequest_SetOperationId_33 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_33(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_33

// @f4 0x14269e070
namespace ns_bnet_HttpRequest_SetSetupError_33 {
void bnet_HttpRequest_SetSetupError_33(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_33

// @f4 0x1426b9b40
namespace ns_bnet_HttpRequest_dtor_33 {
struct Member_1426b9b40 {
    ~Member_1426b9b40();   // 0x14260c2a0
};

struct Base_1426b9b40 {
    virtual ~Base_1426b9b40();   // 0x14260c030
};

struct HttpRequest_1426b9b40 : public Base_1426b9b40 {
    char unk08[0x215d0];
    Member_1426b9b40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9b40();
};

// src: PDB 1.10.155
HttpRequest_1426b9b40::~HttpRequest_1426b9b40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_33

// @f4 0x1426b9d80
namespace ns_bnet_HttpRequest_GetAdditionalInfo_35 {
struct Inner_1426916c0 {
    char pad00[0xc70];
    char member[1];  // C70
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object_1426916c0* object);

// The member at +0xc70 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_35(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_35

// @f4 0x1426b9da0
namespace ns_bnet_HttpRequest_GetBody_34 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_33(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_34

// @f4 0x1426b9dc0
namespace ns_bnet_HttpRequest_GetBodySize_34 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_34(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_34

// @f4 0x1426b9dd0
namespace ns_bnet_HttpRequest_GetOperationId_34 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_34(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_34

// @f4 0x1426b9de0
namespace ns_bnet_HttpRequest_GetSetupError_34 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_34(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_34

// @f4 0x1426b9df0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_35 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_35(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_35

// @f4 0x1426b9e00
namespace ns_bnet_HttpRequest_SetAdditionalInfo_35 {
extern "C" {
    extern void bnet_impl_detail_FixedString_Append_19(void* rcx);
}

struct bnet_HttpRequest_SetAdditionalInfo_33_Object
{
    uint8_t unk00[0x22648];
    void* ptr;
};

struct bnet_HttpRequest_SetAdditionalInfo_33_Inner
{
    uint8_t unk00[0xc68];
    uint64_t unk0c68;
};

extern "C" void bnet_HttpRequest_SetAdditionalInfo_33(bnet_HttpRequest_SetAdditionalInfo_33_Object* self)
{
    bnet_HttpRequest_SetAdditionalInfo_33_Inner* inner = (bnet_HttpRequest_SetAdditionalInfo_33_Inner*)self->ptr;
    if (inner->unk0c68 == 0)
    {
        bnet_HttpRequest_SetAdditionalInfo_33_Inner* arg_rcx = (bnet_HttpRequest_SetAdditionalInfo_33_Inner*)((uint8_t*)inner + 0xc60);
        uint64_t* field_0x08 = (uint64_t*)((uint8_t*)arg_rcx + 0x8);
        *field_0x08 = 0;
        arg_rcx->unk00[0x10] = 0;
        bnet_impl_detail_FixedString_Append_19(arg_rcx);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_35

// @f4 0x1426b9e40
namespace ns_bnet_HttpRequest_SetError_34 {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
template <class R, class A> class Callback;

struct Session_1426b9e40 {
    char pad[0xa40];
    uint64_t value;
};

void bnet_impl_UniquePtrFactory_StaticCast_84(void* a, Session_1426b9e40** b, uint64_t c, uint64_t d, int e);

template <class T>
class HttpRequest {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void* bnet_HttpRequest_SetError_34(void* a, uint64_t b, uint64_t c);

    char pad08[0x22640];
    Session_1426b9e40* session;     // 0x22648
};

template <class T>
void* HttpRequest<T>::bnet_HttpRequest_SetError_34(void* a, uint64_t b, uint64_t c)
{
    session->value = b;
    bnet_impl_UniquePtrFactory_StaticCast_84(a, &session, b, c, 0);
    return a;
}

template class HttpRequest<Callback<SessionAuthResult, HttpResponseInfo> >;

}
}   // namespace ns_bnet_HttpRequest_SetError_34

// @f4 0x1426b9e90
namespace ns_bnet_HttpRequest_SetOperationId_34 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_34(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_34

// @f4 0x1426b9ea0
namespace ns_bnet_HttpRequest_SetSetupError_34 {
void bnet_HttpRequest_SetSetupError_34(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_34

// @f4 0x1426bb620
namespace ns_bnet_HttpRequest_ctor_33 {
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

struct HttpRequest_1426bbfe0 { void AddUserAgentHeader(const void* globalInfo); };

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
class LegalDocument;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426bbfe0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_33

// @f4 0x1426bbe20
namespace ns_bnet_HttpRequest_dtor_34 {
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
}   // namespace ns_bnet_HttpRequest_dtor_34

// @f4 0x1426bc320
namespace ns_bnet_HttpRequest_GetAdditionalInfo_36 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_36();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_36()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_36

// @f4 0x1426bc370
namespace ns_bnet_HttpRequest_GetBody_35 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_34(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_35

// @f4 0x1426bc390
namespace ns_bnet_HttpRequest_GetBodySize_35 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_35(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_35

// @f4 0x1426bc3a0
namespace ns_bnet_HttpRequest_GetOperationId_35 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_35(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_35

// @f4 0x1426bc3b0
namespace ns_bnet_HttpRequest_GetSetupError_35 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_35(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_35

// @f4 0x1426bc3c0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_36 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_36(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_36

// @f4 0x1426bc3d0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_36 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_34(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_36

// @f4 0x1426bc400
namespace ns_bnet_HttpRequest_SetError_35 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_40(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_35(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_40(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_35

// @f4 0x1426bc430
namespace ns_bnet_HttpRequest_SetOperationId_35 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_35(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_35

// @f4 0x1426bc590
namespace ns_bnet_HttpRequest_SetSetupError_35 {
void bnet_HttpRequest_SetSetupError_35(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_35

// @f4 0x1426c1a50
namespace ns_bnet_HttpRequest_ctor_34 {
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

struct HttpRequest_1426c1fd0 { void AddUserAgentHeader(const void* globalInfo); };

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
class BeamUserData;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamUserData>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c1fd0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_34

// @f4 0x1426c1df0
namespace ns_bnet_HttpRequest_dtor_35 {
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
}   // namespace ns_bnet_HttpRequest_dtor_35

// @f4 0x1426c2250
namespace ns_bnet_HttpRequest_GetAdditionalInfo_37 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_37();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_37()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_37

// @f4 0x1426c22c0
namespace ns_bnet_HttpRequest_GetBody_36 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_35(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_36

// @f4 0x1426c22e0
namespace ns_bnet_HttpRequest_GetBodySize_36 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_36(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_36

// @f4 0x1426c22f0
namespace ns_bnet_HttpRequest_GetOperationId_36 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_36(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_36

// @f4 0x1426c2300
namespace ns_bnet_HttpRequest_GetSetupError_36 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_36(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_36

// @f4 0x1426c2310
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_37 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_37(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_37

// @f4 0x1426c2320
namespace ns_bnet_HttpRequest_SetAdditionalInfo_37 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_35(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_37

// @f4 0x1426c2360
namespace ns_bnet_HttpRequest_SetError_36 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_91(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_36(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_91(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_36

// @f4 0x1426c23a0
namespace ns_bnet_HttpRequest_SetOperationId_36 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_36(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_36

// @f4 0x1426c2500
namespace ns_bnet_HttpRequest_SetSetupError_36 {
void bnet_HttpRequest_SetSetupError_36(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_36

// @f4 0x1426c30a0
namespace ns_bnet_HttpRequest_dtor_36 {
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
}   // namespace ns_bnet_HttpRequest_dtor_36

// @f4 0x1426c32e0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_38 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_38();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_38()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_38

// @f4 0x1426c3300
namespace ns_bnet_HttpRequest_GetBody_37 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_36(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_37

// @f4 0x1426c3320
namespace ns_bnet_HttpRequest_GetBodySize_37 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_37(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_37

// @f4 0x1426c3330
namespace ns_bnet_HttpRequest_GetOperationId_37 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_37(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_37

// @f4 0x1426c3340
namespace ns_bnet_HttpRequest_GetSetupError_37 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_37(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_37

// @f4 0x1426c3350
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_38 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_38(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_38

// @f4 0x1426c3360
namespace ns_bnet_HttpRequest_SetAdditionalInfo_38 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_36(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_38

// @f4 0x1426c33a0
namespace ns_bnet_HttpRequest_SetError_37 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_92(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_37(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_92(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_37

// @f4 0x1426c33e0
namespace ns_bnet_HttpRequest_SetOperationId_37 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_37(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_37

// @f4 0x1426c33f0
namespace ns_bnet_HttpRequest_SetSetupError_37 {
void bnet_HttpRequest_SetSetupError_37(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_37

// @f4 0x1426c3df0
namespace ns_bnet_HttpRequest_ctor_35 {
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

struct HttpRequest_1426c4310 { void AddUserAgentHeader(const void* globalInfo); };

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
class UpgradeTokenResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UpgradeTokenResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c4310*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_35

// @f4 0x1426c40b0
namespace ns_bnet_HttpRequest_dtor_37 {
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
}   // namespace ns_bnet_HttpRequest_dtor_37

// @f4 0x1426c46e0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_39 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_39();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_39()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_39

// @f4 0x1426c4770
namespace ns_bnet_HttpRequest_GetBody_38 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_37(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_38

// @f4 0x1426c4790
namespace ns_bnet_HttpRequest_GetBodySize_38 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_38(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_38

// @f4 0x1426c47a0
namespace ns_bnet_HttpRequest_GetOperationId_38 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_38(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_38

// @f4 0x1426c47b0
namespace ns_bnet_HttpRequest_GetSetupError_38 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_38(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_38

// @f4 0x1426c4840
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_39 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_39(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_39

// @f4 0x1426c4850
namespace ns_bnet_HttpRequest_SetAdditionalInfo_39 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_37(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_39

// @f4 0x1426c4890
namespace ns_bnet_HttpRequest_SetError_38 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_93(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_38(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_93(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_38

// @f4 0x1426c48d0
namespace ns_bnet_HttpRequest_SetOperationId_38 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_38(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_38

// @f4 0x1426c4a30
namespace ns_bnet_HttpRequest_SetSetupError_38 {
void bnet_HttpRequest_SetSetupError_38(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_38

// @f4 0x1426c69d0
namespace ns_bnet_HttpRequest_ctor_36 {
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

struct HttpRequest_1426c6ee0 { void AddUserAgentHeader(const void* globalInfo); };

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
class ExternalAccountInfo;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::ExternalAccountInfo>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c6ee0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_36

// @f4 0x1426c6c30
namespace ns_bnet_HttpRequest_dtor_38 {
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
}   // namespace ns_bnet_HttpRequest_dtor_38

// @f4 0x1426c7280
namespace ns_bnet_HttpRequest_GetAdditionalInfo_40 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_40();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_40()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_40

// @f4 0x1426c72a0
namespace ns_bnet_HttpRequest_GetBody_39 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_38(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_39

// @f4 0x1426c72c0
namespace ns_bnet_HttpRequest_GetBodySize_39 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_39(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_39

// @f4 0x1426c72d0
namespace ns_bnet_HttpRequest_GetOperationId_39 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_39(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_39

// @f4 0x1426c72e0
namespace ns_bnet_HttpRequest_GetSetupError_39 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_39(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_39

// @f4 0x1426c72f0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_40 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_40(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_40

// @f4 0x1426c7310
namespace ns_bnet_HttpRequest_SetAdditionalInfo_40 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_38(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_40

// @f4 0x1426c7340
namespace ns_bnet_HttpRequest_SetError_39 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_94(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_39(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_94(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_39

// @f4 0x1426c7370
namespace ns_bnet_HttpRequest_SetOperationId_39 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_39(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_39

// @f4 0x1426c74d0
namespace ns_bnet_HttpRequest_SetSetupError_39 {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void bnet_HttpRequest_SetSetupError_39(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_HttpRequest_SetSetupError_39

// @f4 0x1426d9e70
namespace ns_bnet_HttpRequest_ctor_37 {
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

struct HttpRequest_1426da1c0 { void AddUserAgentHeader(const void* globalInfo); };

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
class SessionAuthResult;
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
bnet::HttpRequest<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426da1c0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_37

// @f4 0x1426dc260
namespace ns_bnet_HttpRequest_ctor_38 {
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

struct HttpRequest_1426dc6f0 { void AddUserAgentHeader(const void* globalInfo); };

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
class CdpAuthenticationResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpAuthenticationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426dc6f0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_38

// @f4 0x1426dc490
namespace ns_bnet_HttpRequest_dtor_39 {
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
}   // namespace ns_bnet_HttpRequest_dtor_39

// @f4 0x1426dc9c0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_41 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* GetData();
};

void* DataContainer::GetData()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_41

// @f4 0x1426dc9e0
namespace ns_bnet_HttpRequest_GetBody_40 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_39(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_40

// @f4 0x1426dca00
namespace ns_bnet_HttpRequest_GetBodySize_40 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_40(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_40

// @f4 0x1426dca10
namespace ns_bnet_HttpRequest_GetOperationId_40 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_40(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_40

// @f4 0x1426dca20
namespace ns_bnet_HttpRequest_GetSetupError_40 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_40(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_40

// @f4 0x1426dca30
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_41 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_41(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_41

// @f4 0x1426dca40
namespace ns_bnet_HttpRequest_SetAdditionalInfo_41 {
void bnet_impl_detail_FixedString_Append_19(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_39(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_19(apArg1);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_41

// @f4 0x1426dca80
namespace ns_bnet_HttpRequest_SetError_40 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_95(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_40(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_95(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_40

// @f4 0x1426dcac0
namespace ns_bnet_HttpRequest_SetOperationId_40 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_40(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_40

// @f4 0x1426dcc20
namespace ns_bnet_HttpRequest_SetSetupError_40 {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void bnet_HttpRequest_SetSetupError_40(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_HttpRequest_SetSetupError_40

// @f4 0x1426dd5a0
namespace ns_bnet_HttpRequest_ctor_39 {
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

struct HttpRequest_1426dd900 { void AddUserAgentHeader(const void* globalInfo); };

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
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426dd900*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_39

// @f4 0x1426dd720
namespace ns_bnet_HttpRequest_dtor_40 {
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
}   // namespace ns_bnet_HttpRequest_dtor_40

// @f4 0x1426ddb30
namespace ns_bnet_HttpRequest_GetAdditionalInfo_42 {
struct Inner {
    char pad00[0x290];
    char member[1];  // 290
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object* object);

// The member at +0x290 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_41(Object* object)
{
    Inner* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_42

// @f4 0x1426ddb50
namespace ns_bnet_HttpRequest_GetBody_41 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_40(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_41

// @f4 0x1426ddb70
namespace ns_bnet_HttpRequest_GetBodySize_41 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize_41(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_41

// @f4 0x1426ddb80
namespace ns_bnet_HttpRequest_GetOperationId_41 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_41(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_41

// @f4 0x1426ddb90
namespace ns_bnet_HttpRequest_GetSetupError_41 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_41(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_41

// @f4 0x1426ddba0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_42 {
extern "C" bool bnet_GlobalInfo_IsSslCertificateIgnored(const void* self);

namespace bnet
{
    class HttpResponseInfo;

    namespace _impl
    {
        template<typename T>
        class StdAllocator
        {
        };

        template<int Capacity, bool A, bool B, typename Allocator>
        class FixedString
        {
        };
    }

    template<typename ResultT, typename InfoT>
    class Callback
    {
    };

    template<typename CallbackT>
    class HttpRequest
    {
    public:
        char m_pad[0x22658];
        char m_subobject;

        bool GetResponseState() const;
    };

    // src: RTTI (bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::HttpResponseInfo>>, virtual function slot 12)
    template<>
    bool HttpRequest<Callback<_impl::FixedString<40, true, true, _impl::StdAllocator<char>>, HttpResponseInfo>>::GetResponseState() const
    {
        return bnet_GlobalInfo_IsSslCertificateIgnored(&m_subobject);
    }
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_42

// @f4 0x1426ddbb0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_42 {
struct LargeStruct {
    uint8_t unk00[0x22648];
};

extern void bnet_impl_detail_FixedString_Append_19(void* arg);

void bnet_HttpRequest_SetAdditionalInfo_40(LargeStruct* large)
{
    void* inner = *(void**)((uint8_t*)large + 0x22648);
    if (*(uint64_t*)((uint8_t*)inner + 0x288) == 0) {
        uint8_t* block = (uint8_t*)inner + 0x280;
        *(uint64_t*)(block + 8) = 0;
        *(uint8_t*)(block + 0x10) = 0;
        bnet_impl_detail_FixedString_Append_19(block);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_42

// @f4 0x1426ddbf0
namespace ns_bnet_HttpRequest_SetError_41 {
uint64_t bnet_impl_UniquePtrFactory_StaticCast_96(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_41(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x60) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_96(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace ns_bnet_HttpRequest_SetError_41

// @f4 0x1426ddc30
namespace ns_bnet_HttpRequest_SetOperationId_41 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_41(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_41

// @f4 0x1426ddd90
namespace ns_bnet_HttpRequest_SetSetupError_41 {
void bnet_HttpRequest_SetSetupError_41(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_41

// @f4 0x1426dddc0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char {
class Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Call(void* argument);  // slot 6
};

// Forwards the member at +0x10 of the argument to the target's slot 6.
void bnet_HttpRequest_SetAdditionalInfo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(Target* target, char* argument)
{
    target->Call(argument + 0x10);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char

// @f4 0x1426dde30
namespace ns_bnet_HttpRequest_ctor_40 {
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

struct HttpRequest_1426de020 { void AddUserAgentHeader(const void* globalInfo); };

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
class BeamAuthResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamAuthResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426de020*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_40

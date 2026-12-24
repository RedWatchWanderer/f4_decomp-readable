// Functions of bnet/CallbackWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <algorithm>
#include <vector>
#include <xutility>
#include <type_traits>
#include <cstring>
#include <string.h>
#include <cstdint>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>

// @f4 0x1425df280
namespace ns_bnet_CallbackWrapper_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor

// @f4 0x1425df290
namespace ns_bnet_CallbackWrapper_dtor_2 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_2(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_2

// @f4 0x1425df7a0
namespace ns_bnet_CallbackWrapper_Call {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call

// @f4 0x1425df7b0
namespace ns_bnet_CallbackWrapper_Call_2 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_2()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_2

// @f4 0x1425df7c0
namespace ns_bnet_CallbackWrapper_Clone {
class CallbackWrapper_1425df7c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425df7c0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425df7c0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_3(const CallbackWrapper_1425df7c0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df7c0.
class CallbackWrapper_1425df7c0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425df7c0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425df7c0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone

// @f4 0x1425df820
namespace ns_bnet_CallbackWrapper_Clone_2 {
class CallbackWrapper_1425df820;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425df820* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425df820*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_5(const CallbackWrapper_1425df820& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df820.
class CallbackWrapper_1425df820
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425df820
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425df820::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_2

// @f4 0x1425dfe60
namespace ns_bnet_CallbackWrapper_MakePtr {
class CallbackWrapper_1425dfe60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425dfe60* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425dfe60*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_4(CallbackWrapper_1425dfe60& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfe60.
class CallbackWrapper_1425dfe60
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425dfe60
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425dfe60::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr

// @f4 0x1425dfec0
namespace ns_bnet_CallbackWrapper_MakePtr_2 {
class CallbackWrapper_1425dfec0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425dfec0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425dfec0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_6(CallbackWrapper_1425dfec0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfec0.
class CallbackWrapper_1425dfec0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425dfec0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425dfec0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_2

// @f4 0x1425f37f0
namespace ns_bnet_CallbackWrapper_Call_3 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_3()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_3

// @f4 0x1425f3800
namespace ns_bnet_CallbackWrapper_Call_4 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_4()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_4

// @f4 0x1425f3a20
namespace ns_bnet_CallbackWrapper_Clone_3 {
class CallbackWrapper_1425f3a20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425f3a20* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f3a20*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_7(const CallbackWrapper_1425f3a20& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_3(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a20.
class CallbackWrapper_1425f3a20
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425f3a20
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425f3a20::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_7(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_3

// @f4 0x1425f3a80
namespace ns_bnet_CallbackWrapper_Clone_4 {
class CallbackWrapper_1425f3a80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425f3a80* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f3a80*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_9(const CallbackWrapper_1425f3a80& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_4(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a80.
class CallbackWrapper_1425f3a80
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425f3a80
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425f3a80::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_9(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_4

// @f4 0x1425f9cc0
namespace ns_bnet_CallbackWrapper_dtor_5 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_5(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_5

// @f4 0x1425faa30
namespace ns_bnet_CallbackWrapper_Call_5 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_5()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_5

// @f4 0x1425faaf0
namespace ns_bnet_CallbackWrapper_Clone_5 {
class CallbackWrapper_1425faaf0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425faaf0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425faaf0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_11(const CallbackWrapper_1425faaf0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_5(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425faaf0.
class CallbackWrapper_1425faaf0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425faaf0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425faaf0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_5(bnet_CallbackFactory_Create_11(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_5

// @f4 0x1425fafc0
namespace ns_bnet_CallbackWrapper_MakePtr_5 {
class CallbackWrapper_1425fafc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425fafc0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425fafc0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_12(CallbackWrapper_1425fafc0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_5(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425fafc0.
class CallbackWrapper_1425fafc0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425fafc0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425fafc0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_5(bnet_CallbackFactory_Create_12(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_5

// @f4 0x1425fe370
namespace ns_bnet_CallbackWrapper_ctor {
extern "C" void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self);
extern "C" void* bnet_CallbackWrapper_vftable_7;

struct CallbackWrapper {
    uint64_t unk00;
    uint8_t unk08[0xe68];
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
};

extern "C" CallbackWrapper* bnet_CallbackWrapper_ctor(CallbackWrapper* self, CallbackWrapper* other)
{
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(self);
    *(void**)self = &bnet_CallbackWrapper_vftable_7;
    self->unkE70 = other->unkE70;
    self->unkE78 = other->unkE78;
    self->unkE80 = other->unkE80;
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_ctor

// @f4 0x1425fe3d0
namespace ns_bnet_CallbackWrapper_ctor_lambda_2a3d0974 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
    uint8_t padc71[0x1ff];
    void* me70; // +0xe70
    void* me78; // +0xe78
    void* me80; // +0xe80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
extern unsigned char bnet_CallbackWrapper_vftable_7[];
void bnet_SessionAuthResult_ctor_void(void*, void*);

void* bnet_CallbackWrapper_ctor_lambda_2a3d0974(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_void(&apArg1->m18, apArg2);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    apArg1->m0 = bnet_CallbackWrapper_vftable_7;
    apArg1->me70 = apArg2->m0;
    apArg1->me78 = apArg2->m8;
    apArg1->me80 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_lambda_2a3d0974

// @f4 0x1425fe470
namespace ns_bnet_CallbackWrapper_ctor_2 {
struct AuthenticationFlow;

struct CallbackHeader
{
    const void* vtable;
    int64_t requestId;
    bool cancelled;
};

struct ResponseState
{
    uint8_t storage[0xa28];
};

template <size_t Capacity>
struct InlineText
{
    uint64_t length;
    char text[Capacity];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct ResponseMetadata
{
    uint64_t completionTime;
    int64_t responseId;
    uint64_t responseFlags;

    void Reset()
    {
        memset(&completionTime, 0, sizeof(completionTime));
        responseId = -1;
    }
};

struct CallbackMethod
{
    void* function;
    intptr_t thisAdjustment;
};

struct AuthenticationCallback
{
    CallbackHeader header;
    ResponseState response;
    ResponseMetadata metadata;
    InlineText<0x208> responseText;
    InlineText<0x200> diagnosticText;
    AuthenticationFlow* receiver;
    CallbackMethod method;
};

extern const void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
extern const void* bnet_CallbackWrapper_vftable_7[];
void bnet_SessionAuthResult_ctor_void(ResponseState* response);

AuthenticationCallback* bnet_CallbackWrapper_ctor_2(AuthenticationCallback* callback, const AuthenticationCallback& source)
{
    callback->header.vtable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    callback->header.requestId = source.header.requestId;
    callback->header.cancelled = source.header.cancelled;
    bnet_SessionAuthResult_ctor_void(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->header.vtable = bnet_CallbackWrapper_vftable_7;
    callback->receiver = source.receiver;
    callback->method = source.method;
    return callback;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_2

// @f4 0x1425fedf0
namespace ns_bnet_CallbackWrapper_dtor_6 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_6(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_6

// @f4 0x1425fee00
namespace ns_bnet_CallbackWrapper_dtor_7 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_7(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_7

// @f4 0x1425fee10
namespace ns_bnet_CallbackWrapper_dtor_8 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void bnet_SessionAuthResult_dtor();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.bnet_SessionAuthResult_dtor(); }
    Result m_result;
};

}

void bnet_CallbackWrapper_dtor_8(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_CallbackWrapper_dtor_8

// @f4 0x1425ffd50
namespace ns_bnet_CallbackWrapper_Call_6 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long bnet_CallbackWrapper_Call_6(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace ns_bnet_CallbackWrapper_Call_6

// @f4 0x1425ffd90
namespace ns_bnet_CallbackWrapper_Call_7 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long bnet_CallbackWrapper_Call_7(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace ns_bnet_CallbackWrapper_Call_7

// @f4 0x1425ffdd0
namespace ns_bnet_CallbackWrapper_Call_8 {
struct SessionAuthResult {
    uint64_t unk00;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
};

struct HttpResponseInfo {
    uint64_t unk00;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};

// The stored function of a callback wrapper.
struct StoredCallback {
    void bnet_CallbackWrapper_Call_helper(void* context, SessionAuthResult* result, void* owner, HttpResponseInfo* response);
};

// A callback together with the arguments it is to be called with.
struct CallbackWrapper {
    virtual ~CallbackWrapper();
    virtual void Call();

    void bnet_Callback_DefaultData();

    void* context;
    bool prepared;
    SessionAuthResult result;
    void* owner;
    HttpResponseInfo response;
    StoredCallback callback;
};

// Calls the stored callback with the stored arguments, preparing them first if that has not been done.
void CallbackWrapper::Call()
{
    void* callbackOwner = owner;
    if (!prepared) {
        bnet_Callback_DefaultData();
    }
    callback.bnet_CallbackWrapper_Call_helper(context, &result, callbackOwner, &response);
}
}   // namespace ns_bnet_CallbackWrapper_Call_8

// @f4 0x1425ffe40
namespace ns_bnet_CallbackWrapper_Clone_6 {
class CallbackWrapper_1425ffe40;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425ffe40* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425ffe40*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_13(const CallbackWrapper_1425ffe40& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_7(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffe40.
class CallbackWrapper_1425ffe40
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425ffe40
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425ffe40::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_7(bnet_CallbackFactory_Create_13(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_6

// @f4 0x1425ffea0
namespace ns_bnet_CallbackWrapper_Clone_7 {
class CallbackWrapper_1425ffea0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1425ffea0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425ffea0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_15(const CallbackWrapper_1425ffea0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_8(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffea0.
class CallbackWrapper_1425ffea0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425ffea0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425ffea0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_8(bnet_CallbackFactory_Create_15(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_7

// @f4 0x1425fff00
namespace ns_bnet_CallbackWrapper_Clone_8 {
class CallbackWrapper_1425fff00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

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

    CallbackWrapper_1425fff00* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425fff00*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_17(const CallbackWrapper_1425fff00& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_9(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425fff00.
class CallbackWrapper_1425fff00
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x1425fff00
bnet_UniquePtr_dtor_6 CallbackWrapper_1425fff00::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_9(bnet_CallbackFactory_Create_17(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_8

// @f4 0x142600230
namespace ns_bnet_CallbackWrapper_MakePtr_6 {
class CallbackWrapper_142600230;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_142600230* m_ptr;
    void (*m_deleter)(CallbackWrapper_142600230*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_14(CallbackWrapper_142600230& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_7(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600230.
class CallbackWrapper_142600230
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142600230
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_142600230::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_7(bnet_CallbackFactory_Create_14(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_6

// @f4 0x142600290
namespace ns_bnet_CallbackWrapper_MakePtr_7 {
class CallbackWrapper_142600290;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_142600290* m_ptr;
    void (*m_deleter)(CallbackWrapper_142600290*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_16(CallbackWrapper_142600290& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_8(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600290.
class CallbackWrapper_142600290
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142600290
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_142600290::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_8(bnet_CallbackFactory_Create_16(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_7

// @f4 0x1426002f0
namespace ns_bnet_CallbackWrapper_MakePtr_8 {
class CallbackWrapper_1426002f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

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

    CallbackWrapper_1426002f0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426002f0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_18(CallbackWrapper_1426002f0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_9(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426002f0.
class CallbackWrapper_1426002f0
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x1426002f0
bnet_UniquePtr_dtor_6 CallbackWrapper_1426002f0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_9(bnet_CallbackFactory_Create_18(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_8

// @f4 0x14260b890
namespace ns_bnet_CallbackWrapper_dtor_9 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_9(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_9

// @f4 0x14260b8a0
namespace ns_bnet_CallbackWrapper_dtor_10 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_10(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_10

// @f4 0x14260b8b0
namespace ns_bnet_CallbackWrapper_dtor_11 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_11(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_11

// @f4 0x14260d740
namespace ns_bnet_CallbackWrapper_Call_9 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_9()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_9

// @f4 0x14260d750
namespace ns_bnet_CallbackWrapper_Call_10 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_10()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_10

// @f4 0x14260d760
namespace ns_bnet_CallbackWrapper_Call_11 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_11()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_11

// @f4 0x14260d820
namespace ns_bnet_CallbackWrapper_Clone_9 {
class CallbackWrapper_14260d820;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_14260d820* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d820*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_19(const CallbackWrapper_14260d820& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_10(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d820.
class CallbackWrapper_14260d820
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14260d820
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_14260d820::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_10(bnet_CallbackFactory_Create_19(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_9

// @f4 0x14260d880
namespace ns_bnet_CallbackWrapper_Clone_10 {
class CallbackWrapper_14260d880;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_14260d880* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d880*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_21(const CallbackWrapper_14260d880& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_11(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d880.
class CallbackWrapper_14260d880
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14260d880
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_14260d880::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_11(bnet_CallbackFactory_Create_21(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_10

// @f4 0x14260d8e0
namespace ns_bnet_CallbackWrapper_Clone_11 {
class CallbackWrapper_14260d8e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_14260d8e0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d8e0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_23(const CallbackWrapper_14260d8e0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_12(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d8e0.
class CallbackWrapper_14260d8e0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14260d8e0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_14260d8e0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_12(bnet_CallbackFactory_Create_23(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_11

// @f4 0x14260eb70
namespace ns_bnet_CallbackWrapper_MakePtr_9 {
class CallbackWrapper_14260eb70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_14260eb70* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260eb70*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_20(CallbackWrapper_14260eb70& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_10(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260eb70.
class CallbackWrapper_14260eb70
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14260eb70
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_14260eb70::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_10(bnet_CallbackFactory_Create_20(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_9

// @f4 0x14260ebd0
namespace ns_bnet_CallbackWrapper_MakePtr_10 {
class CallbackWrapper_14260ebd0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_14260ebd0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260ebd0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_22(CallbackWrapper_14260ebd0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_11(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ebd0.
class CallbackWrapper_14260ebd0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14260ebd0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_14260ebd0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_11(bnet_CallbackFactory_Create_22(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_10

// @f4 0x14260ec30
namespace ns_bnet_CallbackWrapper_MakePtr_11 {
class CallbackWrapper_14260ec30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_14260ec30* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260ec30*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_24(CallbackWrapper_14260ec30& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_12(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ec30.
class CallbackWrapper_14260ec30
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14260ec30
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_14260ec30::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_12(bnet_CallbackFactory_Create_24(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_11

// @f4 0x142614be0
namespace ns_bnet_CallbackWrapper_dtor_12 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_12(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_12

// @f4 0x142614e30
namespace ns_bnet_CallbackWrapper_Call_12 {
struct Object;

struct Member11_Object
{
	char data[0x7];
};

struct Member20_Object
{
	char data[0x428];
};

struct Member448_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x1];
	Member11_Object k11;
	unsigned __int64 u18;
	Member20_Object k20;
	Member448_Object k448;
};

void bnet_CallbackWrapper_Call_helper_2(void*, unsigned __int64, void*, unsigned __int64, void*);

void bnet_CallbackWrapper_Call_12(Object* apThis)
{
	bnet_CallbackWrapper_Call_helper_2(&apThis->k448, apThis->u8, &apThis->k11, apThis->u18, &apThis->k20);
}
}   // namespace ns_bnet_CallbackWrapper_Call_12

// @f4 0x142614e80
namespace ns_bnet_CallbackWrapper_Clone_12 {
class CallbackWrapper_142614e80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_142614e80* m_ptr;
    void (*m_deleter)(CallbackWrapper_142614e80*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_25(const CallbackWrapper_142614e80& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_13(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x142614e80.
class CallbackWrapper_142614e80
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x142614e80
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_142614e80::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_13(bnet_CallbackFactory_Create_25(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_12

// @f4 0x142615030
namespace ns_bnet_CallbackWrapper_MakePtr_12 {
class CallbackWrapper_142615030;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_142615030* m_ptr;
    void (*m_deleter)(CallbackWrapper_142615030*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_26(CallbackWrapper_142615030& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_13(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142615030.
class CallbackWrapper_142615030
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142615030
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_142615030::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_13(bnet_CallbackFactory_Create_26(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_12

// @f4 0x1426bed40
namespace ns_bnet_CallbackWrapper_dtor_14 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_14(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_14

// @f4 0x1426bfc80
namespace ns_bnet_CallbackWrapper_Call_14 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_14()
{
}
}   // namespace ns_bnet_CallbackWrapper_Call_14

// @f4 0x1426bfdc0
namespace ns_bnet_CallbackWrapper_Clone_14 {
class CallbackWrapper_1426bfdc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1426bfdc0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426bfdc0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_107(const CallbackWrapper_1426bfdc0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_86(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1426bfdc0.
class CallbackWrapper_1426bfdc0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426bfdc0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1426bfdc0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_86(bnet_CallbackFactory_Create_107(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_14

// @f4 0x1426c0240
namespace ns_bnet_CallbackWrapper_MakePtr_14 {
class CallbackWrapper_1426c0240;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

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

    CallbackWrapper_1426c0240* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426c0240*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_108(CallbackWrapper_1426c0240& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_86(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426c0240.
class CallbackWrapper_1426c0240
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1426c0240
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1426c0240::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_86(bnet_CallbackFactory_Create_108(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_14

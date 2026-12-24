// Functions of bnet/CallbackWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <new>
#include <type_traits>
#include <utility>
#include <stdexcept>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <bitset>
#include <chrono>

// @f4 0x1425f1cf0
namespace ns_bnet_CallbackWrapper_dtor_3 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_3(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_3

// @f4 0x1425f1d00
namespace ns_bnet_CallbackWrapper_dtor_4 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_4(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackWrapper_dtor_4

// @f4 0x1425f5170
namespace ns_bnet_CallbackWrapper_MakePtr_3 {
class CallbackWrapper_1425f5170;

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

    CallbackWrapper_1425f5170* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f5170*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_8(CallbackWrapper_1425f5170& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_3(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425f5170.
class CallbackWrapper_1425f5170
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425f5170
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425f5170::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_8(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_3

// @f4 0x1425f51d0
namespace ns_bnet_CallbackWrapper_MakePtr_4 {
class CallbackWrapper_1425f51d0;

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

    CallbackWrapper_1425f51d0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f51d0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_10(CallbackWrapper_1425f51d0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_4(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425f51d0.
class CallbackWrapper_1425f51d0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425f51d0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackWrapper_1425f51d0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_10(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_4

// @f4 0x14264a000
namespace ns_bnet_CallbackWrapper_ctor_3 {
extern const void* const bnet_CallbackWrapper_vftable_14[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackWrapper_vftable_14;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_3

// @f4 0x14264a060
namespace ns_bnet_CallbackWrapper_ctor_lambda_588386b9 {
// src: PC_PDB_2019 0x14264a060 (declaration types; members are read and written at byte offsets)

extern uint8_t bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
extern uint8_t bnet_CallbackWrapper_vftable_14[];
uint64_t bnet_SessionAuthResult_ctor_void(uint8_t*);

uint64_t bnet_CallbackWrapper_ctor_lambda_588386b9(uint8_t* a0, uint64_t a1)
{
    *(uint64_t*)(a0 + 0x8) = 0xffffffffffffffffull;
    *(uint8_t*)(a0 + 0x10) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_void((a0 + 0x18));
    *(uint64_t*)(a0 + 0xa40) = (uint64_t)0;
    ((uint64_t*)(a0 + 0xa48))[0] = 0xffffffffffffffffull;
    *(uint64_t*)(a0 + 0xa58) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xa60) = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0xc68) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc70) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)bnet_CallbackWrapper_vftable_14;
    *(uint64_t*)(a0 + 0xe70) = *(uint64_t*)((uint8_t*)(uint8_t*)a1);
    *(uint64_t*)(a0 + 0xe78) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x8);
    *(uint64_t*)(a0 + 0xe80) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x10);
    return (uint64_t)a0;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_lambda_588386b9

// @f4 0x14264a100
namespace ns_bnet_CallbackWrapper_ctor_4 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackWrapper_vftable_14[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14264a100_Sub1 {
    uint64_t m00;
    _14264a100_Sub1() : m00((uint64_t)-1) {}
};

struct _14264a100_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264a100_Sub2() : m00(0), m08(0) {}
};

struct _14264a100_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14264a100_Base(const _14264a100_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14264a100_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264a100_CallbackWrapper : public _14264a100_Base {
    uint64_t a40;
    _14264a100_Sub1 s1;
    uint8_t padA50[8];
    _14264a100_Sub2 s2;
    uint8_t padA68[0x200];
    _14264a100_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14264a100_Tail tail;

    _14264a100_CallbackWrapper(const _14264a100_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14264a100_CallbackWrapper::_14264a100_CallbackWrapper(const _14264a100_CallbackWrapper& o)
    : _14264a100_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackWrapper_vftable_14;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_4

// @f4 0x14264a270
namespace ns_bnet_CallbackWrapper_dtor_13 {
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

void bnet_CallbackWrapper_dtor_13(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_CallbackWrapper_dtor_13

// @f4 0x14264a680
namespace ns_bnet_CallbackWrapper_Call_13 {
extern "C" void bnet_Callback_DefaultData(void* self);
extern "C" void bnet_CallbackWrapper_Call_helper_3(void* a, void* b, void* c, void* d, void* e);

struct Cls {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0xa30];
    void* f0a40;
    uint8_t unk0a48[0x428];
    uint8_t f0e70;
};

extern "C" void bnet_CallbackWrapper_Call_13(Cls* self)
{
    void* rdi = self->f0a40;
    if (self->unk10[0] == 0) {
        bnet_Callback_DefaultData(self);
    }
    bnet_CallbackWrapper_Call_helper_3(&self->f0e70, self->f08, &self->unk10[8], rdi, &self->unk0a48[0]);
}
}   // namespace ns_bnet_CallbackWrapper_Call_13

// @f4 0x14264a6d0
namespace ns_bnet_CallbackWrapper_Clone_13 {
class CallbackWrapper_14264a6d0;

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

    CallbackWrapper_14264a6d0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14264a6d0*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_39(const CallbackWrapper_14264a6d0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_37(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14264a6d0.
class CallbackWrapper_14264a6d0
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14264a6d0
bnet_UniquePtr_dtor_6 CallbackWrapper_14264a6d0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_37(bnet_CallbackFactory_Create_39(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_13

// @f4 0x14264a980
namespace ns_bnet_CallbackWrapper_MakePtr_13 {
class CallbackWrapper_14264a980;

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

    CallbackWrapper_14264a980* m_ptr;
    void (*m_deleter)(CallbackWrapper_14264a980*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_40(CallbackWrapper_14264a980& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_37(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14264a980.
class CallbackWrapper_14264a980
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14264a980
bnet_UniquePtr_dtor_6 CallbackWrapper_14264a980::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_37(bnet_CallbackFactory_Create_40(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_13

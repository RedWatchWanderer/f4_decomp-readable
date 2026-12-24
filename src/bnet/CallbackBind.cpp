// Functions of bnet/CallbackBind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include <utility>
#include <vector>
#include <atomic>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <xutility>

// @f4 0x142616b30
namespace ns_bnet_CallbackBind_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor

// @f4 0x142616b40
namespace ns_bnet_CallbackBind_dtor_2 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_2(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_2

// @f4 0x1426170f0
namespace ns_bnet_CallbackBind_Call {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call

// @f4 0x142617130
namespace ns_bnet_CallbackBind_Call_2 {
struct bnet_CallbackBind_Call_2_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28[0x428];
    uint64_t unk450;
    void* unk458;
    int32_t unk460;
};

extern "C" void bnet_CallbackBind_Call_2(bnet_CallbackBind_Call_2_Struct* self)
{
    bnet_CallbackBind_Call_2_Struct* r10 = self;
    if (self->unk10 == 0) {
        self->unk18 = 0;
    }
    uint64_t r9 = r10->unk20;
    uint64_t r8 = r10->unk18;
    uint64_t rdx = r10->unk08;
    void* rax = reinterpret_cast<uint8_t*>(self) + 0x28;
    int64_t rcx = static_cast<int64_t>(self->unk460);
    rcx += r10->unk450;
    typedef void (*Func)(int64_t, uint64_t, uint64_t, uint64_t, void*);
    Func func = reinterpret_cast<Func>(r10->unk458);
    func(rcx, rdx, r8, r9, rax);
}
}   // namespace ns_bnet_CallbackBind_Call_2

// @f4 0x142617340
namespace ns_bnet_CallbackBind_Clone {
class CallbackBind_142617340;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617340Ptr
{
public:
    ~CallbackBind_142617340Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617340* m_ptr;
    void (*m_deleter)(CallbackBind_142617340*);
};

CallbackBind_142617340Ptr bnet_CallbackFactory_Create_27(const CallbackBind_142617340& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_14(CallbackBind_142617340Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142617340.
class CallbackBind_142617340
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x142617340
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142617340::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_14(bnet_CallbackFactory_Create_27(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone

// @f4 0x1426173a0
namespace ns_bnet_CallbackBind_Clone_2 {
class CallbackBind_1426173a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426173a0Ptr
{
public:
    ~CallbackBind_1426173a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426173a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426173a0*);
};

CallbackBind_1426173a0Ptr bnet_CallbackFactory_Create_29(const CallbackBind_1426173a0& source);
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_15(CallbackBind_1426173a0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426173a0.
class CallbackBind_1426173a0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426173a0
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor CallbackBind_1426173a0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_15(bnet_CallbackFactory_Create_29(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_2

// @f4 0x142617b00
namespace ns_bnet_CallbackBind_MakePtr {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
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
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    UniquePtr<CB> bnet_CallbackBind_MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

bnet::UniquePtr<LegalCallbackBind> bnet_CallbackFactory_Create_28(LegalCallbackBind&& arBind);              // CallbackFactory::Create<...>
bnet::UniquePtr<LegalCallback> bnet_impl_UniquePtrFactory_StaticCast_14(bnet::UniquePtr<LegalCallbackBind>&& arPtr);   // UniquePtrFactory::StaticCast<...>

// unnamed CallbackBind<...>::MakePtr instantiation (same shape as 0x1425d6380)
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::bnet_CallbackBind_MakePtr() {
    return bnet_impl_UniquePtrFactory_StaticCast_14(bnet_CallbackFactory_Create_28(std::move(*this)));
}
}   // namespace ns_bnet_CallbackBind_MakePtr

// @f4 0x142617b60
namespace ns_bnet_CallbackBind_MakePtr_2 {
class CallbackBind_142617b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617b60Ptr
{
public:
    ~CallbackBind_142617b60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617b60* m_ptr;
    void (*m_deleter)(CallbackBind_142617b60*);
};

CallbackBind_142617b60Ptr bnet_CallbackFactory_Create_30(CallbackBind_142617b60& source);
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_15(CallbackBind_142617b60Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142617b60.
class CallbackBind_142617b60
{
public:
    virtual bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142617b60
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor CallbackBind_142617b60::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_15(bnet_CallbackFactory_Create_30(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_2

// @f4 0x14261b610
namespace ns_bnet_CallbackBind_dtor_3 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_3(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_3

// @f4 0x14261b620
namespace ns_bnet_CallbackBind_dtor_4 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_4

// @f4 0x14261b670
namespace ns_bnet_CallbackBind_dtor_5 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_5

// @f4 0x14261b6c0
namespace ns_bnet_CallbackBind_dtor_6 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_6

// @f4 0x14261c370
namespace ns_bnet_CallbackBind_Call_3 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_3(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_3

// @f4 0x14261c3b0
namespace ns_bnet_CallbackBind_Call_4 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_4

// @f4 0x14261c440
namespace ns_bnet_CallbackBind_Call_5 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_5

// @f4 0x14261c4d0
namespace ns_bnet_CallbackBind_Call_6 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_6

// @f4 0x14261c600
namespace ns_bnet_CallbackBind_Clone_3 {
class CallbackBind_14261c600;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c600* m_ptr;
    void (*m_deleter)(CallbackBind_14261c600*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_31(const CallbackBind_14261c600& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_17(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c600.
class CallbackBind_14261c600
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14261c600
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14261c600::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_17(bnet_CallbackFactory_Create_31(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_3

// @f4 0x14261c660
namespace ns_bnet_CallbackBind_Clone_4 {
class CallbackBind_14261c660;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_17
{
public:
    ~bnet_UniquePtr_dtor_17();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c660* m_ptr;
    void (*m_deleter)(CallbackBind_14261c660*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_33(const CallbackBind_14261c660& source);
bnet_UniquePtr_dtor_17 bnet_impl_UniquePtrFactory_StaticCast_18(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c660.
class CallbackBind_14261c660
{
public:
    virtual bnet_UniquePtr_dtor_17 Clone() const;
};

// src: PDB 1.10.155 0x14261c660
bnet_UniquePtr_dtor_17 CallbackBind_14261c660::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_18(bnet_CallbackFactory_Create_33(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_4

// @f4 0x14261c6c0
namespace ns_bnet_CallbackBind_Clone_5 {
class CallbackBind_14261c6c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_18
{
public:
    ~bnet_UniquePtr_dtor_18();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c6c0* m_ptr;
    void (*m_deleter)(CallbackBind_14261c6c0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_35(const CallbackBind_14261c6c0& source);
bnet_UniquePtr_dtor_18 bnet_impl_UniquePtrFactory_StaticCast_19(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c6c0.
class CallbackBind_14261c6c0
{
public:
    virtual bnet_UniquePtr_dtor_18 Clone() const;
};

// src: PDB 1.10.155 0x14261c6c0
bnet_UniquePtr_dtor_18 CallbackBind_14261c6c0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_19(bnet_CallbackFactory_Create_35(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_5

// @f4 0x14261c720
namespace ns_bnet_CallbackBind_Clone_6 {
class CallbackBind_14261c720;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_4
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c720* m_ptr;
    void (*m_deleter)(CallbackBind_14261c720*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_37(const CallbackBind_14261c720& source);
bnet_UniquePtr_dtor_BSModsManager_4 bnet_impl_UniquePtrFactory_StaticCast_20(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c720.
class CallbackBind_14261c720
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_4 Clone() const;
};

// src: PDB 1.10.155 0x14261c720
bnet_UniquePtr_dtor_BSModsManager_4 CallbackBind_14261c720::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_20(bnet_CallbackFactory_Create_37(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_6

// @f4 0x14261d6f0
namespace ns_bnet_CallbackBind_MakePtr_3 {
class CallbackBind_14261d6f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d6f0* m_ptr;
    void (*m_deleter)(CallbackBind_14261d6f0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_32(CallbackBind_14261d6f0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_17(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d6f0.
class CallbackBind_14261d6f0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14261d6f0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14261d6f0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_17(bnet_CallbackFactory_Create_32(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_3

// @f4 0x14261d750
namespace ns_bnet_CallbackBind_MakePtr_4 {
class CallbackBind_14261d750;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_17
{
public:
    ~bnet_UniquePtr_dtor_17();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d750* m_ptr;
    void (*m_deleter)(CallbackBind_14261d750*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_34(CallbackBind_14261d750& source);
bnet_UniquePtr_dtor_17 bnet_impl_UniquePtrFactory_StaticCast_18(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d750.
class CallbackBind_14261d750
{
public:
    virtual bnet_UniquePtr_dtor_17 MakePtr();
};

// src: PDB 1.10.155 0x14261d750
bnet_UniquePtr_dtor_17 CallbackBind_14261d750::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_18(bnet_CallbackFactory_Create_34(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_4

// @f4 0x14261d7b0
namespace ns_bnet_CallbackBind_MakePtr_5 {
class CallbackBind;

// bnet::UniquePtr<bnet::Callback<...>>, named after its destructor.
class bnet_UniquePtr_dtor_18
{
public:
    ~bnet_UniquePtr_dtor_18();

    void* ptr;
    void (*deleter)(void*);
};
typedef bnet_UniquePtr_dtor_18 CallbackPtr;

// bnet::UniquePtr of the concrete callback.
class BindPtr
{
public:
    ~BindPtr()
    {
        if (deleter)
            deleter(ptr);
    }

    CallbackBind* ptr;
    void (*deleter)(CallbackBind*);
};

BindPtr bnet_CallbackFactory_Create_36(CallbackBind& source);
CallbackPtr bnet_impl_UniquePtrFactory_StaticCast_19(BindPtr&& source);

// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo>, bnet::DownloadFlow>
class CallbackBind
{
public:
    virtual CallbackPtr MakePtr();
};

// src: PDB 1.10.155 0x14261d7b0
CallbackPtr CallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_19(bnet_CallbackFactory_Create_36(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_5

// @f4 0x14261d810
namespace ns_bnet_CallbackBind_MakePtr_6 {
class CallbackBind_14261d810;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_4
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d810* m_ptr;
    void (*m_deleter)(CallbackBind_14261d810*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_38(CallbackBind_14261d810& source);
bnet_UniquePtr_dtor_BSModsManager_4 bnet_impl_UniquePtrFactory_StaticCast_20(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d810.
class CallbackBind_14261d810
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_4 MakePtr();
};

// src: PDB 1.10.155 0x14261d810
bnet_UniquePtr_dtor_BSModsManager_4 CallbackBind_14261d810::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_20(bnet_CallbackFactory_Create_38(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_6

// @f4 0x14264ece0
namespace ns_bnet_CallbackBind_dtor_7 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_4(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_7

// @f4 0x14264ecf0
namespace ns_bnet_CallbackBind_dtor_8 {
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1,
// bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo>,
// bnet::ListLegalDocumentsFlow>::~CallbackBind  // src: PDB 1.10.155

namespace bnet
{
class LegalDocument;
class HttpResponseInfo;

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <class T, int N, int B, class A>
class FixedVector;
}  // namespace _impl

// Owns a heap object through its destroy function.  // src: PDB 1.10.155
template <class T>
class UniquePtr
{
public:
    T* object;               // 0x00
    void (*destroy)(void*);  // 0x08

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

// Common base of every callback.  // src: PDB 1.10.155
class BaseCallback
{
public:
    virtual ~BaseCallback()
    {
    }

    char pad08[0x10];  // 0x08
};

// A callback binding a callable to the object it was bound to.  // src: PDB 1.10.155
template <class R, class A>
class Callback : public BaseCallback
{
public:
    R payload;  // 0x18

    ~Callback();
};

template <class R, class A>
Callback<R, A>::~Callback()
{
}

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > > LegalDocsPayload;
typedef Callback<LegalDocsPayload, HttpResponseInfo> LegalDocsCallback;
}  // namespace bnet

// src: PDB 1.10.155
void bnet_CallbackBind_dtor_5(bnet::LegalDocsCallback* self)
{
    self->bnet::Callback<bnet::LegalDocsPayload, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_CallbackBind_dtor_8

// @f4 0x14264f020
namespace ns_bnet_CallbackBind_Call_7 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_4(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_7

// @f4 0x14264f060
namespace ns_bnet_CallbackBind_Call_8 {
namespace {

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr() : ptr(nullptr), deleter(nullptr) {}

    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }

    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }

    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = nullptr;
    }
};

struct HttpResponseInfo {
    uint8_t data[0x428];
};

struct FlowBaseA {
    uint64_t a;
};

struct FlowBaseB {
    uint64_t b;
};

struct ListLegalDocumentsFlow : FlowBaseA, FlowBaseB {
};

struct CallbackBind {
    void* vftable;
    uint64_t arg1;
    bool hasResult;
    uint8_t pad11[7];
    UniquePtr result;
    uint64_t arg3;
    HttpResponseInfo response;
    ListLegalDocumentsFlow* target;
    void (ListLegalDocumentsFlow::*method)(uint64_t, UniquePtr&, uint64_t, const HttpResponseInfo&);
};

} // namespace

void bnet_CallbackBind_Call_5(CallbackBind* self) {
    uint64_t arg3 = self->arg3;
    if (!self->hasResult) {
        UniquePtr tmp;
        tmp.Take(self->result);
        tmp.Reset();
    }
    UniquePtr& res = self->result;
    (self->target->*self->method)(self->arg1, res, arg3, self->response);
}
}   // namespace ns_bnet_CallbackBind_Call_8

// @f4 0x14264f100
namespace ns_bnet_CallbackBind_Clone_7 {
class CallbackBind_14264f100;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f100* m_ptr;
    void (*m_deleter)(CallbackBind_14264f100*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_41(const CallbackBind_14264f100& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_38(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f100.
class CallbackBind_14264f100
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14264f100
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14264f100::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_38(bnet_CallbackFactory_Create_41(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_7

// @f4 0x14264f160
namespace ns_bnet_CallbackBind_Clone_8 {
class CallbackBind_14264f160;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSBNetAccountManager
{
public:
    ~bnet_UniquePtr_dtor_BSBNetAccountManager();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f160* m_ptr;
    void (*m_deleter)(CallbackBind_14264f160*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_43(const CallbackBind_14264f160& source);
bnet_UniquePtr_dtor_BSBNetAccountManager bnet_impl_UniquePtrFactory_StaticCast_39(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f160.
class CallbackBind_14264f160
{
public:
    virtual bnet_UniquePtr_dtor_BSBNetAccountManager Clone() const;
};

// src: PDB 1.10.155 0x14264f160
bnet_UniquePtr_dtor_BSBNetAccountManager CallbackBind_14264f160::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_39(bnet_CallbackFactory_Create_43(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_8

// @f4 0x14264f2b0
namespace ns_bnet_CallbackBind_MakePtr_7 {
class CallbackBind_14264f2b0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f2b0* m_ptr;
    void (*m_deleter)(CallbackBind_14264f2b0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_42(CallbackBind_14264f2b0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_38(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f2b0.
class CallbackBind_14264f2b0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14264f2b0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14264f2b0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_38(bnet_CallbackFactory_Create_42(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_7

// @f4 0x14264f310
namespace ns_bnet_CallbackBind_MakePtr_8 {
class CallbackBind_14264f310;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSBNetAccountManager
{
public:
    ~bnet_UniquePtr_dtor_BSBNetAccountManager();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f310* m_ptr;
    void (*m_deleter)(CallbackBind_14264f310*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_44(CallbackBind_14264f310& source);
bnet_UniquePtr_dtor_BSBNetAccountManager bnet_impl_UniquePtrFactory_StaticCast_39(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f310.
class CallbackBind_14264f310
{
public:
    virtual bnet_UniquePtr_dtor_BSBNetAccountManager MakePtr();
};

// src: PDB 1.10.155 0x14264f310
bnet_UniquePtr_dtor_BSBNetAccountManager CallbackBind_14264f310::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_39(bnet_CallbackFactory_Create_44(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_8

// @f4 0x1426527f0
namespace ns_bnet_CallbackBind_dtor_9 {

struct BaseCallbackStub {
    virtual ~BaseCallbackStub() {}

    uint64_t m_unk08;
    uint64_t m_unk10;
};

struct bnet_CallbackBind_dtor_6 : public BaseCallbackStub {
    void* m_context;
    void (*m_cleanup)(void*);

    virtual ~bnet_CallbackBind_dtor_6();
};

bnet_CallbackBind_dtor_6::~bnet_CallbackBind_dtor_6() {
    if (m_cleanup) {
        m_cleanup(m_context);
    }
    m_context = nullptr;
}
}   // namespace ns_bnet_CallbackBind_dtor_9

// @f4 0x142652840
namespace ns_bnet_CallbackBind_dtor_10 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_10

// @f4 0x142653000
namespace ns_bnet_CallbackBind_Call_9 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_9

// @f4 0x142653090
namespace ns_bnet_CallbackBind_Call_10 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_10

// @f4 0x142653170
namespace ns_bnet_CallbackBind_Clone_9 {
class CallbackBind_142653170;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSBNetAccountManager
{
public:
    ~bnet_UniquePtr_dtor_BSBNetAccountManager();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653170* m_ptr;
    void (*m_deleter)(CallbackBind_142653170*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_45(const CallbackBind_142653170& source);
bnet_UniquePtr_dtor_BSBNetAccountManager bnet_impl_UniquePtrFactory_StaticCast_42(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142653170.
class CallbackBind_142653170
{
public:
    virtual bnet_UniquePtr_dtor_BSBNetAccountManager Clone() const;
};

// src: PDB 1.10.155 0x142653170
bnet_UniquePtr_dtor_BSBNetAccountManager CallbackBind_142653170::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_42(bnet_CallbackFactory_Create_45(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_9

// @f4 0x1426531d0
namespace ns_bnet_CallbackBind_Clone_10 {
class CallbackBind_1426531d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_42
{
public:
    ~bnet_UniquePtr_dtor_42();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426531d0* m_ptr;
    void (*m_deleter)(CallbackBind_1426531d0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_47(const CallbackBind_1426531d0& source);
bnet_UniquePtr_dtor_42 bnet_impl_UniquePtrFactory_StaticCast_43(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426531d0.
class CallbackBind_1426531d0
{
public:
    virtual bnet_UniquePtr_dtor_42 Clone() const;
};

// src: PDB 1.10.155 0x1426531d0
bnet_UniquePtr_dtor_42 CallbackBind_1426531d0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_43(bnet_CallbackFactory_Create_47(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_10

// @f4 0x142653330
namespace ns_bnet_CallbackBind_MakePtr_9 {
class CallbackBind_142653330;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSBNetAccountManager
{
public:
    ~bnet_UniquePtr_dtor_BSBNetAccountManager();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653330* m_ptr;
    void (*m_deleter)(CallbackBind_142653330*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_46(CallbackBind_142653330& source);
bnet_UniquePtr_dtor_BSBNetAccountManager bnet_impl_UniquePtrFactory_StaticCast_42(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653330.
class CallbackBind_142653330
{
public:
    virtual bnet_UniquePtr_dtor_BSBNetAccountManager MakePtr();
};

// src: PDB 1.10.155 0x142653330
bnet_UniquePtr_dtor_BSBNetAccountManager CallbackBind_142653330::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_42(bnet_CallbackFactory_Create_46(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_9

// @f4 0x142653390
namespace ns_bnet_CallbackBind_MakePtr_10 {
class CallbackBind_142653390;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_42
{
public:
    ~bnet_UniquePtr_dtor_42();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653390* m_ptr;
    void (*m_deleter)(CallbackBind_142653390*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_48(CallbackBind_142653390& source);
bnet_UniquePtr_dtor_42 bnet_impl_UniquePtrFactory_StaticCast_43(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653390.
class CallbackBind_142653390
{
public:
    virtual bnet_UniquePtr_dtor_42 MakePtr();
};

// src: PDB 1.10.155 0x142653390
bnet_UniquePtr_dtor_42 CallbackBind_142653390::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_43(bnet_CallbackFactory_Create_48(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_10

// @f4 0x142654080
namespace ns_bnet_CallbackBind_ctor {
extern const void* const bnet_CallbackBind_vftable_37[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_37;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor

// @f4 0x1426540e0
namespace ns_bnet_CallbackBind_ctor_2 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_37[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _1426540e0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426540e0_Sub1 {
    uint64_t m00;
    _1426540e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426540e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426540e0_Sub2() : m00(0), m08(0) {}
};

struct _1426540e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426540e0_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _1426540e0_CallbackBind : public _1426540e0_Base {
    uint64_t a40;
    _1426540e0_Sub1 s1;
    uint8_t padA50[8];
    _1426540e0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426540e0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426540e0_Pair fn;

    _1426540e0_CallbackBind(void* tgt, const _1426540e0_Pair* method);
};

// src: reasoned name
_1426540e0_CallbackBind::_1426540e0_CallbackBind(void* tgt, const _1426540e0_Pair* method)
    : _1426540e0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_37;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_2

// @f4 0x142654180
namespace ns_bnet_CallbackBind_ctor_3 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_37[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142654180_Sub1 {
    uint64_t m00;
    _142654180_Sub1() : m00((uint64_t)-1) {}
};

struct _142654180_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654180_Sub2() : m00(0), m08(0) {}
};

struct _142654180_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654180_Base(const _142654180_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142654180_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142654180_CallbackWrapper : public _142654180_Base {
    uint64_t a40;
    _142654180_Sub1 s1;
    uint8_t padA50[8];
    _142654180_Sub2 s2;
    uint8_t padA68[0x200];
    _142654180_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142654180_Tail tail;

    _142654180_CallbackWrapper(const _142654180_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142654180_CallbackWrapper::_142654180_CallbackWrapper(const _142654180_CallbackWrapper& o)
    : _142654180_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_37;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_3

// @f4 0x142654460
namespace ns_bnet_CallbackBind_dtor_11 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_7(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_11

// @f4 0x142654590
namespace ns_bnet_CallbackBind_Call_11 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint8_t unknown018[0xa28];
    void* unknowna40;
    uint8_t unknowna48[0x428];
    uint8_t* unknowne70;
    void (*unknowne78)(uint8_t*, void*, uint8_t*, void*, uint8_t*);
    int32_t unknowne80;
};

void bnet_Callback_DefaultData(Object* object);

void bnet_CallbackBind_Call_6(Object* object)
{
    void* field = object->unknowna40;
    if (object->unknown010 == 0)
        bnet_Callback_DefaultData(object);
    object->unknowne78(object->unknowne80 + object->unknowne70, object->unknown008, object->unknown018, field, object->unknowna48);
}
}   // namespace ns_bnet_CallbackBind_Call_11

// @f4 0x1426545f0
namespace ns_bnet_CallbackBind_Clone_11 {
class CallbackBind_1426545f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426545f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426545f0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_49(const CallbackBind_1426545f0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_44(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426545f0.
class CallbackBind_1426545f0
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x1426545f0
bnet_UniquePtr_dtor_6 CallbackBind_1426545f0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_44(bnet_CallbackFactory_Create_49(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_11

// @f4 0x142654650
namespace ns_bnet_CallbackBind_MakePtr_11 {
class CallbackBind_142654650;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142654650* m_ptr;
    void (*m_deleter)(CallbackBind_142654650*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_50(CallbackBind_142654650& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_44(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142654650.
class CallbackBind_142654650
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142654650
bnet_UniquePtr_dtor_6 CallbackBind_142654650::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_44(bnet_CallbackFactory_Create_50(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_11

// @f4 0x142654a80
namespace ns_bnet_CallbackBind_ctor_4 {
extern "C" void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self, const void* other);
extern "C" uint8_t bnet_CallbackBind_vftable_38[];

// A callback binding: the shared base has its own copy step, and this class
// keeps three pointers above it.  src: RTTI (class key
// ??_7?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@6B@)
struct CallbackBind
{
    void* m_pVtable;               // 0x0000
    uint8_t m_auRest[0xe70 - 8];   // 0x0008
    uint64_t m_uiFieldE70;         // 0x0e70
    uint64_t m_uiFieldE78;         // 0x0e78
    uint64_t m_uiFieldE80;         // 0x0e80
};

CallbackBind* CopyCallbackBind(CallbackBind* self, const CallbackBind* other)
{
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(self, other);
    self->m_pVtable = bnet_CallbackBind_vftable_38;
    self->m_uiFieldE70 = other->m_uiFieldE70;
    self->m_uiFieldE78 = other->m_uiFieldE78;
    self->m_uiFieldE80 = other->m_uiFieldE80;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_4

// @f4 0x142654ae0
namespace ns_bnet_CallbackBind_ctor_5 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_38[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142654ae0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142654ae0_Sub1 {
    uint64_t m00;
    _142654ae0_Sub1() : m00((uint64_t)-1) {}
};

struct _142654ae0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654ae0_Sub2() : m00(0), m08(0) {}
};

struct _142654ae0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654ae0_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142654ae0_CallbackBind : public _142654ae0_Base {
    uint64_t a40;
    _142654ae0_Sub1 s1;
    uint8_t padA50[8];
    _142654ae0_Sub2 s2;
    uint8_t padA68[0x200];
    _142654ae0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142654ae0_Pair fn;

    _142654ae0_CallbackBind(void* tgt, const _142654ae0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142654ae0_CallbackBind::_142654ae0_CallbackBind(void* tgt, const _142654ae0_Pair* method)
    : _142654ae0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_38;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_5

// @f4 0x142654b80
namespace ns_bnet_CallbackBind_ctor_6 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_38[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142654b80_Sub1 {
    uint64_t m00;
    _142654b80_Sub1() : m00((uint64_t)-1) {}
};

struct _142654b80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654b80_Sub2() : m00(0), m08(0) {}
};

struct _142654b80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654b80_Base(const _142654b80_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142654b80_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142654b80_CallbackWrapper : public _142654b80_Base {
    uint64_t a40;
    _142654b80_Sub1 s1;
    uint8_t padA50[8];
    _142654b80_Sub2 s2;
    uint8_t padA68[0x200];
    _142654b80_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142654b80_Tail tail;

    _142654b80_CallbackWrapper(const _142654b80_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142654b80_CallbackWrapper::_142654b80_CallbackWrapper(const _142654b80_CallbackWrapper& o)
    : _142654b80_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_38;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_6

// @f4 0x142654e50
namespace ns_bnet_CallbackBind_dtor_12 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_8(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_12

// @f4 0x142654f80
namespace ns_bnet_CallbackBind_Call_12 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_7(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_12

// @f4 0x142654fe0
namespace ns_bnet_CallbackBind_Clone_12 {
class CallbackBind_142654fe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142654fe0* m_ptr;
    void (*m_deleter)(CallbackBind_142654fe0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_51(const CallbackBind_142654fe0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_45(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142654fe0.
class CallbackBind_142654fe0
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142654fe0
bnet_UniquePtr_dtor_6 CallbackBind_142654fe0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_45(bnet_CallbackFactory_Create_51(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_12

// @f4 0x142655040
namespace ns_bnet_CallbackBind_MakePtr_12 {
class CallbackBind_142655040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655040* m_ptr;
    void (*m_deleter)(CallbackBind_142655040*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_52(CallbackBind_142655040& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_45(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655040.
class CallbackBind_142655040
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142655040
bnet_UniquePtr_dtor_6 CallbackBind_142655040::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_45(bnet_CallbackFactory_Create_52(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_12

// @f4 0x142655490
namespace ns_bnet_CallbackBind_ctor_7 {
extern const void* const bnet_CallbackBind_vftable_39[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_39;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_7

// @f4 0x1426554f0
namespace ns_bnet_CallbackBind_ctor_8 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_39[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _1426554f0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426554f0_Sub1 {
    uint64_t m00;
    _1426554f0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426554f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426554f0_Sub2() : m00(0), m08(0) {}
};

struct _1426554f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426554f0_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _1426554f0_CallbackBind : public _1426554f0_Base {
    uint64_t a40;
    _1426554f0_Sub1 s1;
    uint8_t padA50[8];
    _1426554f0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426554f0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426554f0_Pair fn;

    _1426554f0_CallbackBind(void* tgt, const _1426554f0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_1426554f0_CallbackBind::_1426554f0_CallbackBind(void* tgt, const _1426554f0_Pair* method)
    : _1426554f0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_39;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_8

// @f4 0x142655590
namespace ns_bnet_CallbackBind_ctor_9 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_39[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142655590_Sub1 {
    uint64_t m00;
    _142655590_Sub1() : m00((uint64_t)-1) {}
};

struct _142655590_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142655590_Sub2() : m00(0), m08(0) {}
};

struct _142655590_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142655590_Base(const _142655590_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142655590_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142655590_CallbackWrapper : public _142655590_Base {
    uint64_t a40;
    _142655590_Sub1 s1;
    uint8_t padA50[8];
    _142655590_Sub2 s2;
    uint8_t padA68[0x200];
    _142655590_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142655590_Tail tail;

    _142655590_CallbackWrapper(const _142655590_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142655590_CallbackWrapper::_142655590_CallbackWrapper(const _142655590_CallbackWrapper& o)
    : _142655590_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_39;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_9

// @f4 0x1426558c0
namespace ns_bnet_CallbackBind_dtor_13 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_9(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_13

// @f4 0x1426559f0
namespace ns_bnet_CallbackBind_Call_13 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_8(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_13

// @f4 0x142655a50
namespace ns_bnet_CallbackBind_Clone_13 {
class CallbackBind_142655a50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655a50* m_ptr;
    void (*m_deleter)(CallbackBind_142655a50*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_53(const CallbackBind_142655a50& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_46(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142655a50.
class CallbackBind_142655a50
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142655a50
bnet_UniquePtr_dtor_6 CallbackBind_142655a50::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_46(bnet_CallbackFactory_Create_53(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_13

// @f4 0x142655ac0
namespace ns_bnet_CallbackBind_MakePtr_13 {
class CallbackBind_142655ac0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655ac0* m_ptr;
    void (*m_deleter)(CallbackBind_142655ac0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_54(CallbackBind_142655ac0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_46(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655ac0.
class CallbackBind_142655ac0
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142655ac0
bnet_UniquePtr_dtor_6 CallbackBind_142655ac0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_46(bnet_CallbackFactory_Create_54(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_13

// @f4 0x142657070
namespace ns_bnet_CallbackBind_ctor_10 {
extern const void* const bnet_CallbackBind_vftable_41[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_41;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_10

// @f4 0x1426570d0
namespace ns_bnet_CallbackBind_ctor_11 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_41[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _1426570d0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426570d0_Sub1 {
    uint64_t m00;
    _1426570d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426570d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426570d0_Sub2() : m00(0), m08(0) {}
};

struct _1426570d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426570d0_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _1426570d0_CallbackBind : public _1426570d0_Base {
    uint64_t a40;
    _1426570d0_Sub1 s1;
    uint8_t padA50[8];
    _1426570d0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426570d0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426570d0_Pair fn;

    _1426570d0_CallbackBind(void* tgt, const _1426570d0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_1426570d0_CallbackBind::_1426570d0_CallbackBind(void* tgt, const _1426570d0_Pair* method)
    : _1426570d0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_41;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_11

// @f4 0x142657170
namespace ns_bnet_CallbackBind_ctor_12 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_41[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142657170_Sub1 {
    uint64_t m00;
    _142657170_Sub1() : m00((uint64_t)-1) {}
};

struct _142657170_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142657170_Sub2() : m00(0), m08(0) {}
};

struct _142657170_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142657170_Base(const _142657170_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142657170_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142657170_CallbackWrapper : public _142657170_Base {
    uint64_t a40;
    _142657170_Sub1 s1;
    uint8_t padA50[8];
    _142657170_Sub2 s2;
    uint8_t padA68[0x200];
    _142657170_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142657170_Tail tail;

    _142657170_CallbackWrapper(const _142657170_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142657170_CallbackWrapper::_142657170_CallbackWrapper(const _142657170_CallbackWrapper& o)
    : _142657170_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_41;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_12

// @f4 0x142657660
namespace ns_bnet_CallbackBind_dtor_14 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_14

// @f4 0x1426576b0
namespace ns_bnet_CallbackBind_dtor_15 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_10(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_15

// @f4 0x142657a10
namespace ns_bnet_CallbackBind_Call_14 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_14

// @f4 0x142657aa0
namespace ns_bnet_CallbackBind_Call_15 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_9(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_15

// @f4 0x142657b00
namespace ns_bnet_CallbackBind_Clone_14 {
class CallbackBind_142657b00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_48
{
public:
    ~bnet_UniquePtr_dtor_48();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657b00* m_ptr;
    void (*m_deleter)(CallbackBind_142657b00*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_55(const CallbackBind_142657b00& source);
bnet_UniquePtr_dtor_48 bnet_impl_UniquePtrFactory_StaticCast_47(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b00.
class CallbackBind_142657b00
{
public:
    virtual bnet_UniquePtr_dtor_48 Clone() const;
};

// src: PDB 1.10.155 0x142657b00
bnet_UniquePtr_dtor_48 CallbackBind_142657b00::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_47(bnet_CallbackFactory_Create_55(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_14

// @f4 0x142657b60
namespace ns_bnet_CallbackBind_Clone_15 {
class CallbackBind_142657b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657b60* m_ptr;
    void (*m_deleter)(CallbackBind_142657b60*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_57(const CallbackBind_142657b60& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_48(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b60.
class CallbackBind_142657b60
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142657b60
bnet_UniquePtr_dtor_6 CallbackBind_142657b60::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_48(bnet_CallbackFactory_Create_57(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_15

// @f4 0x142657c10
namespace ns_bnet_CallbackBind_MakePtr_14 {
class CallbackBind_142657c10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_48
{
public:
    ~bnet_UniquePtr_dtor_48();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657c10* m_ptr;
    void (*m_deleter)(CallbackBind_142657c10*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_56(CallbackBind_142657c10& source);
bnet_UniquePtr_dtor_48 bnet_impl_UniquePtrFactory_StaticCast_47(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c10.
class CallbackBind_142657c10
{
public:
    virtual bnet_UniquePtr_dtor_48 MakePtr();
};

// src: PDB 1.10.155 0x142657c10
bnet_UniquePtr_dtor_48 CallbackBind_142657c10::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_47(bnet_CallbackFactory_Create_56(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_14

// @f4 0x142657c70
namespace ns_bnet_CallbackBind_MakePtr_15 {
class CallbackBind_142657c70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657c70* m_ptr;
    void (*m_deleter)(CallbackBind_142657c70*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_58(CallbackBind_142657c70& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_48(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c70.
class CallbackBind_142657c70
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142657c70
bnet_UniquePtr_dtor_6 CallbackBind_142657c70::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_48(bnet_CallbackFactory_Create_58(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_15

// @f4 0x142658e10
namespace ns_bnet_CallbackBind_ctor_13 {
extern const void* const bnet_CallbackBind_vftable_43[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_43;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_13

// @f4 0x142658e70
namespace ns_bnet_CallbackBind_ctor_14 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_43[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142658e70_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142658e70_Sub1 {
    uint64_t m00;
    _142658e70_Sub1() : m00((uint64_t)-1) {}
};

struct _142658e70_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658e70_Sub2() : m00(0), m08(0) {}
};

struct _142658e70_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142658e70_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142658e70_CallbackBind : public _142658e70_Base {
    uint64_t a40;
    _142658e70_Sub1 s1;
    uint8_t padA50[8];
    _142658e70_Sub2 s2;
    uint8_t padA68[0x200];
    _142658e70_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142658e70_Pair fn;

    _142658e70_CallbackBind(void* tgt, const _142658e70_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142658e70_CallbackBind::_142658e70_CallbackBind(void* tgt, const _142658e70_Pair* method)
    : _142658e70_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_43;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_14

// @f4 0x142658f10
namespace ns_bnet_CallbackBind_ctor_15 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_43[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142658f10_Sub1 {
    uint64_t m00;
    _142658f10_Sub1() : m00((uint64_t)-1) {}
};

struct _142658f10_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658f10_Sub2() : m00(0), m08(0) {}
};

struct _142658f10_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142658f10_Base(const _142658f10_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142658f10_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658f10_CallbackWrapper : public _142658f10_Base {
    uint64_t a40;
    _142658f10_Sub1 s1;
    uint8_t padA50[8];
    _142658f10_Sub2 s2;
    uint8_t padA68[0x200];
    _142658f10_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142658f10_Tail tail;

    _142658f10_CallbackWrapper(const _142658f10_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142658f10_CallbackWrapper::_142658f10_CallbackWrapper(const _142658f10_CallbackWrapper& o)
    : _142658f10_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_43;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_15

// @f4 0x142659720
namespace ns_bnet_CallbackBind_dtor_16 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_11(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_16

// @f4 0x142659730
namespace ns_bnet_CallbackBind_dtor_17 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_17

// @f4 0x142659780
namespace ns_bnet_CallbackBind_dtor_18 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_12(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_18

// @f4 0x142659a90
namespace ns_bnet_CallbackBind_Call_16 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_10(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_16

// @f4 0x142659ad0
namespace ns_bnet_CallbackBind_Call_17 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_17

// @f4 0x142659b60
namespace ns_bnet_CallbackBind_Call_18 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_11(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_18

// @f4 0x142659bc0
namespace ns_bnet_CallbackBind_Clone_16 {
class CallbackBind_142659bc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659bc0* m_ptr;
    void (*m_deleter)(CallbackBind_142659bc0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_59(const CallbackBind_142659bc0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_49(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659bc0.
class CallbackBind_142659bc0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x142659bc0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142659bc0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_49(bnet_CallbackFactory_Create_59(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_16

// @f4 0x142659c20
namespace ns_bnet_CallbackBind_Clone_17 {
class CallbackBind_142659c20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_48
{
public:
    ~bnet_UniquePtr_dtor_48();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659c20* m_ptr;
    void (*m_deleter)(CallbackBind_142659c20*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_61(const CallbackBind_142659c20& source);
bnet_UniquePtr_dtor_48 bnet_impl_UniquePtrFactory_StaticCast_50(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c20.
class CallbackBind_142659c20
{
public:
    virtual bnet_UniquePtr_dtor_48 Clone() const;
};

// src: PDB 1.10.155 0x142659c20
bnet_UniquePtr_dtor_48 CallbackBind_142659c20::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_50(bnet_CallbackFactory_Create_61(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_17

// @f4 0x142659c80
namespace ns_bnet_CallbackBind_Clone_18 {
class CallbackBind_142659c80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659c80* m_ptr;
    void (*m_deleter)(CallbackBind_142659c80*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_63(const CallbackBind_142659c80& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_51(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c80.
class CallbackBind_142659c80
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142659c80
bnet_UniquePtr_dtor_6 CallbackBind_142659c80::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_51(bnet_CallbackFactory_Create_63(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_18

// @f4 0x142659d70
namespace ns_bnet_CallbackBind_MakePtr_16 {
class CallbackBind_142659d70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659d70* m_ptr;
    void (*m_deleter)(CallbackBind_142659d70*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_60(CallbackBind_142659d70& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_49(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659d70.
class CallbackBind_142659d70
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142659d70
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142659d70::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_49(bnet_CallbackFactory_Create_60(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_16

// @f4 0x142659dd0
namespace ns_bnet_CallbackBind_MakePtr_17 {
class CallbackBind_142659dd0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_48
{
public:
    ~bnet_UniquePtr_dtor_48();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659dd0* m_ptr;
    void (*m_deleter)(CallbackBind_142659dd0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_62(CallbackBind_142659dd0& source);
bnet_UniquePtr_dtor_48 bnet_impl_UniquePtrFactory_StaticCast_50(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659dd0.
class CallbackBind_142659dd0
{
public:
    virtual bnet_UniquePtr_dtor_48 MakePtr();
};

// src: PDB 1.10.155 0x142659dd0
bnet_UniquePtr_dtor_48 CallbackBind_142659dd0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_50(bnet_CallbackFactory_Create_62(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_17

// @f4 0x142659e30
namespace ns_bnet_CallbackBind_MakePtr_18 {
class CallbackBind_142659e30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659e30* m_ptr;
    void (*m_deleter)(CallbackBind_142659e30*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_64(CallbackBind_142659e30& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_51(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659e30.
class CallbackBind_142659e30
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142659e30
bnet_UniquePtr_dtor_6 CallbackBind_142659e30::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_51(bnet_CallbackFactory_Create_64(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_18

// @f4 0x14265a5d0
namespace ns_bnet_CallbackBind_ctor_16 {
extern const void* const bnet_CallbackBind_vftable_45[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_45;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_16

// @f4 0x14265a630
namespace ns_bnet_CallbackBind_ctor_17 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_45[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14265a630_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14265a630_Sub1 {
    uint64_t m00;
    _14265a630_Sub1() : m00((uint64_t)-1) {}
};

struct _14265a630_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265a630_Sub2() : m00(0), m08(0) {}
};

struct _14265a630_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14265a630_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14265a630_CallbackBind : public _14265a630_Base {
    uint64_t a40;
    _14265a630_Sub1 s1;
    uint8_t padA50[8];
    _14265a630_Sub2 s2;
    uint8_t padA68[0x200];
    _14265a630_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14265a630_Pair fn;

    _14265a630_CallbackBind(void* tgt, const _14265a630_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14265a630_CallbackBind::_14265a630_CallbackBind(void* tgt, const _14265a630_Pair* method)
    : _14265a630_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_45;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_17

// @f4 0x14265a6d0
namespace ns_bnet_CallbackBind_ctor_18 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_45[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14265a6d0_Sub1 {
    uint64_t m00;
    _14265a6d0_Sub1() : m00((uint64_t)-1) {}
};

struct _14265a6d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265a6d0_Sub2() : m00(0), m08(0) {}
};

struct _14265a6d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14265a6d0_Base(const _14265a6d0_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14265a6d0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265a6d0_CallbackWrapper : public _14265a6d0_Base {
    uint64_t a40;
    _14265a6d0_Sub1 s1;
    uint8_t padA50[8];
    _14265a6d0_Sub2 s2;
    uint8_t padA68[0x200];
    _14265a6d0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14265a6d0_Tail tail;

    _14265a6d0_CallbackWrapper(const _14265a6d0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14265a6d0_CallbackWrapper::_14265a6d0_CallbackWrapper(const _14265a6d0_CallbackWrapper& o)
    : _14265a6d0_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_45;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_18

// @f4 0x14265a980
namespace ns_bnet_CallbackBind_dtor_19 {

void bnet_SessionAuthResult_dtor(void*);

// The callback's own class: its base only holds the two words after the table.
struct BaseCallback {
    virtual ~BaseCallback() {}

    uint64_t unk08;
    uint64_t unk10;
};

struct Obj : BaseCallback {
    virtual ~Obj() { bnet_SessionAuthResult_dtor(&m_sub); }

    uint64_t m_sub;
    uint64_t m_f20;
    uint64_t m_f28;
    uint64_t m_f30;
};

// src: PC_PDB_2019 0x14265a980
void bnet_CallbackBind_dtor_13(Obj* self)
{
    self->Obj::~Obj();
}

}   // namespace ns_bnet_CallbackBind_dtor_19

// @f4 0x14265aab0
namespace ns_bnet_CallbackBind_Call_19 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_12(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_19

// @f4 0x14265ab10
namespace ns_bnet_CallbackBind_Clone_19 {
class CallbackBind_14265ab10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265ab10* m_ptr;
    void (*m_deleter)(CallbackBind_14265ab10*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_65(const CallbackBind_14265ab10& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_52(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265ab10.
class CallbackBind_14265ab10
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14265ab10
bnet_UniquePtr_dtor_6 CallbackBind_14265ab10::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_52(bnet_CallbackFactory_Create_65(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_19

// @f4 0x14265ab70
namespace ns_bnet_CallbackBind_MakePtr_19 {
class CallbackBind_14265ab70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265ab70* m_ptr;
    void (*m_deleter)(CallbackBind_14265ab70*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_66(CallbackBind_14265ab70& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_52(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265ab70.
class CallbackBind_14265ab70
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14265ab70
bnet_UniquePtr_dtor_6 CallbackBind_14265ab70::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_52(bnet_CallbackFactory_Create_66(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_19

// @f4 0x14265bf00
namespace ns_bnet_CallbackBind_dtor_20 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_14(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_20

// @f4 0x14265bf10
namespace ns_bnet_CallbackBind_dtor_21 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_21

// @f4 0x14265c380
namespace ns_bnet_CallbackBind_Call_20 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_13(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_20

// @f4 0x14265c3c0
namespace ns_bnet_CallbackBind_Call_21 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_21

// @f4 0x14265c460
namespace ns_bnet_CallbackBind_Clone_20 {
class CallbackBind_14265c460;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c460* m_ptr;
    void (*m_deleter)(CallbackBind_14265c460*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_67(const CallbackBind_14265c460& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_53(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c460.
class CallbackBind_14265c460
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14265c460
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14265c460::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_53(bnet_CallbackFactory_Create_67(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_20

// @f4 0x14265c4c0
namespace ns_bnet_CallbackBind_Clone_21 {
class CallbackBind_14265c4c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_55
{
public:
    ~bnet_UniquePtr_dtor_55();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c4c0* m_ptr;
    void (*m_deleter)(CallbackBind_14265c4c0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_69(const CallbackBind_14265c4c0& source);
bnet_UniquePtr_dtor_55 bnet_impl_UniquePtrFactory_StaticCast_54(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c4c0.
class CallbackBind_14265c4c0
{
public:
    virtual bnet_UniquePtr_dtor_55 Clone() const;
};

// src: PDB 1.10.155 0x14265c4c0
bnet_UniquePtr_dtor_55 CallbackBind_14265c4c0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_54(bnet_CallbackFactory_Create_69(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_21

// @f4 0x14265c5f0
namespace ns_bnet_CallbackBind_MakePtr_20 {
class CallbackBind_14265c5f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c5f0* m_ptr;
    void (*m_deleter)(CallbackBind_14265c5f0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_68(CallbackBind_14265c5f0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_53(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c5f0.
class CallbackBind_14265c5f0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14265c5f0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14265c5f0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_53(bnet_CallbackFactory_Create_68(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_20

// @f4 0x14265c650
namespace ns_bnet_CallbackBind_MakePtr_21 {
class CallbackBind_14265c650;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_55
{
public:
    ~bnet_UniquePtr_dtor_55();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c650* m_ptr;
    void (*m_deleter)(CallbackBind_14265c650*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_70(CallbackBind_14265c650& source);
bnet_UniquePtr_dtor_55 bnet_impl_UniquePtrFactory_StaticCast_54(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c650.
class CallbackBind_14265c650
{
public:
    virtual bnet_UniquePtr_dtor_55 MakePtr();
};

// src: PDB 1.10.155 0x14265c650
bnet_UniquePtr_dtor_55 CallbackBind_14265c650::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_54(bnet_CallbackFactory_Create_70(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_21

// @f4 0x142661cd0
namespace ns_bnet_CallbackBind_dtor_22 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_22

// @f4 0x142662150
namespace ns_bnet_CallbackBind_Call_22 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_22

// @f4 0x142662200
namespace ns_bnet_CallbackBind_Clone_22 {
class CallbackBind_142662200;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_61
{
public:
    ~bnet_UniquePtr_dtor_61();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142662200* m_ptr;
    void (*m_deleter)(CallbackBind_142662200*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_71(const CallbackBind_142662200& source);
bnet_UniquePtr_dtor_61 bnet_impl_UniquePtrFactory_StaticCast_58(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142662200.
class CallbackBind_142662200
{
public:
    virtual bnet_UniquePtr_dtor_61 Clone() const;
};

// src: PDB 1.10.155 0x142662200
bnet_UniquePtr_dtor_61 CallbackBind_142662200::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_58(bnet_CallbackFactory_Create_71(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_22

// @f4 0x142662560
namespace ns_bnet_CallbackBind_MakePtr_22 {
class CallbackBind_142662560;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_61
{
public:
    ~bnet_UniquePtr_dtor_61();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142662560* m_ptr;
    void (*m_deleter)(CallbackBind_142662560*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_72(CallbackBind_142662560& source);
bnet_UniquePtr_dtor_61 bnet_impl_UniquePtrFactory_StaticCast_58(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142662560.
class CallbackBind_142662560
{
public:
    virtual bnet_UniquePtr_dtor_61 MakePtr();
};

// src: PDB 1.10.155 0x142662560
bnet_UniquePtr_dtor_61 CallbackBind_142662560::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_58(bnet_CallbackFactory_Create_72(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_22

// @f4 0x142668af0
namespace ns_bnet_CallbackBind_ctor_19 {
extern const void* const bnet_CallbackBind_vftable_49[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_49;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_19

// @f4 0x142668b50
namespace ns_bnet_CallbackBind_ctor_20 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_49[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142668b50_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142668b50_Sub1 {
    uint64_t m00;
    _142668b50_Sub1() : m00((uint64_t)-1) {}
};

struct _142668b50_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142668b50_Sub2() : m00(0), m08(0) {}
};

struct _142668b50_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142668b50_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142668b50_CallbackBind : public _142668b50_Base {
    uint64_t a40;
    _142668b50_Sub1 s1;
    uint8_t padA50[8];
    _142668b50_Sub2 s2;
    uint8_t padA68[0x200];
    _142668b50_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142668b50_Pair fn;

    _142668b50_CallbackBind(void* tgt, const _142668b50_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142668b50_CallbackBind::_142668b50_CallbackBind(void* tgt, const _142668b50_Pair* method)
    : _142668b50_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_49;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_20

// @f4 0x142668bf0
namespace ns_bnet_CallbackBind_ctor_21 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_49[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142668bf0_Sub1 {
    uint64_t m00;
    _142668bf0_Sub1() : m00((uint64_t)-1) {}
};

struct _142668bf0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142668bf0_Sub2() : m00(0), m08(0) {}
};

struct _142668bf0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142668bf0_Base(const _142668bf0_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142668bf0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142668bf0_CallbackWrapper : public _142668bf0_Base {
    uint64_t a40;
    _142668bf0_Sub1 s1;
    uint8_t padA50[8];
    _142668bf0_Sub2 s2;
    uint8_t padA68[0x200];
    _142668bf0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142668bf0_Tail tail;

    _142668bf0_CallbackWrapper(const _142668bf0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142668bf0_CallbackWrapper::_142668bf0_CallbackWrapper(const _142668bf0_CallbackWrapper& o)
    : _142668bf0_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_49;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_21

// @f4 0x142668eb0
namespace ns_bnet_CallbackBind_dtor_23 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_15(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_23

// @f4 0x142668fe0
namespace ns_bnet_CallbackBind_Call_23 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_14(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_23

// @f4 0x142669040
namespace ns_bnet_CallbackBind_Clone_23 {
class CallbackBind_142669040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669040* m_ptr;
    void (*m_deleter)(CallbackBind_142669040*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_73(const CallbackBind_142669040& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_61(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669040.
class CallbackBind_142669040
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142669040
bnet_UniquePtr_dtor_6 CallbackBind_142669040::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_61(bnet_CallbackFactory_Create_73(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_23

// @f4 0x1426690a0
namespace ns_bnet_CallbackBind_MakePtr_23 {
class CallbackBind_1426690a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426690a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426690a0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_74(CallbackBind_1426690a0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_61(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426690a0.
class CallbackBind_1426690a0
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x1426690a0
bnet_UniquePtr_dtor_6 CallbackBind_1426690a0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_61(bnet_CallbackFactory_Create_74(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_23

// @f4 0x1426695a0
namespace ns_bnet_CallbackBind_ctor_22 {
extern const void* const bnet_CallbackBind_vftable_50[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_50;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_22

// @f4 0x142669600
namespace ns_bnet_CallbackBind_ctor_23 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_50[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _142669600_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142669600_Sub1 {
    uint64_t m00;
    _142669600_Sub1() : m00((uint64_t)-1) {}
};

struct _142669600_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142669600_Sub2() : m00(0), m08(0) {}
};

struct _142669600_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142669600_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _142669600_CallbackBind : public _142669600_Base {
    uint64_t a40;
    _142669600_Sub1 s1;
    uint8_t padA50[8];
    _142669600_Sub2 s2;
    uint8_t padA68[0x200];
    _142669600_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142669600_Pair fn;

    _142669600_CallbackBind(void* tgt, const _142669600_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142669600_CallbackBind::_142669600_CallbackBind(void* tgt, const _142669600_Pair* method)
    : _142669600_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_50;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_23

// @f4 0x1426696a0
namespace ns_bnet_CallbackBind_ctor_24 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_50[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _1426696a0_Sub1 {
    uint64_t m00;
    _1426696a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426696a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426696a0_Sub2() : m00(0), m08(0) {}
};

struct _1426696a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426696a0_Base(const _1426696a0_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _1426696a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426696a0_CallbackWrapper : public _1426696a0_Base {
    uint64_t a40;
    _1426696a0_Sub1 s1;
    uint8_t padA50[8];
    _1426696a0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426696a0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _1426696a0_Tail tail;

    _1426696a0_CallbackWrapper(const _1426696a0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_1426696a0_CallbackWrapper::_1426696a0_CallbackWrapper(const _1426696a0_CallbackWrapper& o)
    : _1426696a0_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_50;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_24

// @f4 0x142669920
namespace ns_bnet_CallbackBind_dtor_24 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_16(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_24

// @f4 0x142669a50
namespace ns_bnet_CallbackBind_Call_24 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_15(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_24

// @f4 0x142669ab0
namespace ns_bnet_CallbackBind_Clone_24 {
class CallbackBind_142669ab0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669ab0* m_ptr;
    void (*m_deleter)(CallbackBind_142669ab0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_75(const CallbackBind_142669ab0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_62(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669ab0.
class CallbackBind_142669ab0
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142669ab0
bnet_UniquePtr_dtor_6 CallbackBind_142669ab0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_62(bnet_CallbackFactory_Create_75(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_24

// @f4 0x142669b10
namespace ns_bnet_CallbackBind_MakePtr_24 {
class CallbackBind_142669b10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669b10* m_ptr;
    void (*m_deleter)(CallbackBind_142669b10*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_76(CallbackBind_142669b10& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_62(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142669b10.
class CallbackBind_142669b10
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142669b10
bnet_UniquePtr_dtor_6 CallbackBind_142669b10::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_62(bnet_CallbackFactory_Create_76(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_24

// @f4 0x14266a010
namespace ns_bnet_CallbackBind_ctor_25 {
extern const void* const bnet_CallbackBind_vftable_51[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_51;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_25

// @f4 0x14266a070
namespace ns_bnet_CallbackBind_ctor_26 {
// Constructor of the callback bind that owns a GameAccountExternalLinkConflictResolveFlow result.
// Its object starts with the bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> base and ends with
// the bnet::CallbackBind<Callback<...>, bnet::GameAccountExternalLinkConflictResolveFlow> vtable the constructor
// installs last.
// src: RTTI (both vtable class keys and their RTTI records are present in the executable)

// Vtables written by the constructor.
extern char bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];   // the Callback base's vtable
extern char bnet_CallbackBind_vftable_51[];   // this CallbackBind's vtable

// Builds the callback state subobject at offset 0x18.
void bnet_SessionAuthResult_ctor_void(void* state);

// The state subobject at 0x18. The constructor only hands its address to bnet_SessionAuthResult_ctor_void; nothing else is
// modelled because this function never reads or writes it directly.
struct GaeLinkCallbackState {
    uint8_t storage[0xa28];
};

// A fresh handle, reset to zero.
struct GaeLinkHandle {
    int64_t value;
    GaeLinkHandle() : value(0) {}
};

// A handle that starts out invalid.
struct GaeLinkInvalidHandle {
    int64_t value;
    GaeLinkInvalidHandle() : value(-1) {}
};

// A counter together with an enable flag, both cleared.
struct GaeLinkValueWithFlag {
    int64_t value;
    bool flag;
    GaeLinkValueWithFlag() : value(0), flag(false) {}
};

// Two values captured by the bind.
struct GaeLinkCapturedValues {
    void* first;
    void* second;
};

// Head of the object: the Callback base's vtable, request id, bound flag and state.
struct GaeLinkCallbackHead {
    void* vtable;                    // 0x00
    int64_t requestId;               // 0x08
    bool bound;                      // 0x10
    uint8_t unk11;                   // 0x11
    uint8_t unk12;                   // 0x12
    uint8_t unk13;                   // 0x13
    int32_t unk14;                   // 0x14
    GaeLinkCallbackState state;      // 0x18

    GaeLinkCallbackHead()
    {
        requestId = -1;
        bound = false;
        vtable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        bnet_SessionAuthResult_ctor_void(&state);
    }
};

// Bookkeeping members of the bind, from 0xa40 through 0xe68.
struct GaeLinkCallbackFields {
    GaeLinkHandle pendingId;              // 0xa40
    GaeLinkInvalidHandle invalidId;       // 0xa48
    int64_t unkA50;                       // 0xa50
    GaeLinkValueWithFlag stateValue;      // 0xa58
    uint8_t storageA68[0x200];            // 0xa68, not touched by this constructor
    GaeLinkValueWithFlag pendingState;    // 0xc68
    uint8_t storageC78[0x1f8];            // 0xc78, not touched by this constructor

    GaeLinkCallbackFields() : pendingId(), invalidId(), stateValue(), pendingState() {}
};

struct GaeLinkCallbackBind : GaeLinkCallbackHead, GaeLinkCallbackFields {
    void* owner;            // 0xe70
    void* captured0;        // 0xe78
    void* captured1;        // 0xe80

    GaeLinkCallbackBind(void* owner, const GaeLinkCapturedValues* captured);
};

GaeLinkCallbackBind::GaeLinkCallbackBind(void* owner_, const GaeLinkCapturedValues* captured)
    : owner(owner_)
{
    vtable = bnet_CallbackBind_vftable_51;
    captured0 = captured->first;
    captured1 = captured->second;
}
}   // namespace ns_bnet_CallbackBind_ctor_26

// @f4 0x14266a110
namespace ns_bnet_CallbackBind_ctor_27 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_51[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266a110_Sub1 {
    uint64_t m00;
    _14266a110_Sub1() : m00((uint64_t)-1) {}
};

struct _14266a110_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266a110_Sub2() : m00(0), m08(0) {}
};

struct _14266a110_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266a110_Base(const _14266a110_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266a110_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266a110_CallbackWrapper : public _14266a110_Base {
    uint64_t a40;
    _14266a110_Sub1 s1;
    uint8_t padA50[8];
    _14266a110_Sub2 s2;
    uint8_t padA68[0x200];
    _14266a110_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266a110_Tail tail;

    _14266a110_CallbackWrapper(const _14266a110_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266a110_CallbackWrapper::_14266a110_CallbackWrapper(const _14266a110_CallbackWrapper& o)
    : _14266a110_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_51;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_27

// @f4 0x14266a390
namespace ns_bnet_CallbackBind_dtor_25 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_17(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_25

// @f4 0x14266a4c0
namespace ns_bnet_CallbackBind_Call_25 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_16(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_25

// @f4 0x14266a520
namespace ns_bnet_CallbackBind_Clone_25 {
class CallbackBind_14266a520;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266a520* m_ptr;
    void (*m_deleter)(CallbackBind_14266a520*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_77(const CallbackBind_14266a520& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_63(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266a520.
class CallbackBind_14266a520
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14266a520
bnet_UniquePtr_dtor_6 CallbackBind_14266a520::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_63(bnet_CallbackFactory_Create_77(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_25

// @f4 0x14266a580
namespace ns_bnet_CallbackBind_MakePtr_25 {
class CallbackBind_14266a580;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266a580* m_ptr;
    void (*m_deleter)(CallbackBind_14266a580*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_78(CallbackBind_14266a580& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_63(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266a580.
class CallbackBind_14266a580
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14266a580
bnet_UniquePtr_dtor_6 CallbackBind_14266a580::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_63(bnet_CallbackFactory_Create_78(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_25

// @f4 0x14266afc0
namespace ns_bnet_CallbackBind_ctor_28 {
extern const void* const bnet_CallbackBind_vftable_53[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_53;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_28

// @f4 0x14266b020
namespace ns_bnet_CallbackBind_ctor_29 {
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
extern const void* bnet_CallbackBind_vftable_53[];
void bnet_SessionAuthResult_ctor_void(ResponseState* response);

AuthenticationCallback* bnet_CallbackBind_ctor_10(AuthenticationCallback* callback, AuthenticationFlow* receiver,
                                      const CallbackMethod& method)
{
    callback->header.requestId = -1;
    callback->header.cancelled = false;
    callback->header.vtable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_void(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->receiver = receiver;
    callback->header.vtable = bnet_CallbackBind_vftable_53;
    callback->method = method;
    return callback;
}
}   // namespace ns_bnet_CallbackBind_ctor_29

// @f4 0x14266b0c0
namespace ns_bnet_CallbackBind_ctor_30 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_53[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266b0c0_Sub1 {
    uint64_t m00;
    _14266b0c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266b0c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266b0c0_Sub2() : m00(0), m08(0) {}
};

struct _14266b0c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266b0c0_Base(const _14266b0c0_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266b0c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266b0c0_CallbackWrapper : public _14266b0c0_Base {
    uint64_t a40;
    _14266b0c0_Sub1 s1;
    uint8_t padA50[8];
    _14266b0c0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266b0c0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266b0c0_Tail tail;

    _14266b0c0_CallbackWrapper(const _14266b0c0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266b0c0_CallbackWrapper::_14266b0c0_CallbackWrapper(const _14266b0c0_CallbackWrapper& o)
    : _14266b0c0_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_53;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_30

// @f4 0x14266b4e0
namespace ns_bnet_CallbackBind_dtor_26 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_26

// @f4 0x14266b530
namespace ns_bnet_CallbackBind_dtor_27 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_18(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_27

// @f4 0x14266b710
namespace ns_bnet_CallbackBind_Call_26 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_26

// @f4 0x14266b7a0
namespace ns_bnet_CallbackBind_Call_27 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_17(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_27

// @f4 0x14266b800
namespace ns_bnet_CallbackBind_Clone_26 {
class CallbackBind_14266b800;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_48
{
public:
    ~bnet_UniquePtr_dtor_48();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b800* m_ptr;
    void (*m_deleter)(CallbackBind_14266b800*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_79(const CallbackBind_14266b800& source);
bnet_UniquePtr_dtor_48 bnet_impl_UniquePtrFactory_StaticCast_64(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b800.
class CallbackBind_14266b800
{
public:
    virtual bnet_UniquePtr_dtor_48 Clone() const;
};

// src: PDB 1.10.155 0x14266b800
bnet_UniquePtr_dtor_48 CallbackBind_14266b800::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_64(bnet_CallbackFactory_Create_79(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_26

// @f4 0x14266b860
namespace ns_bnet_CallbackBind_Clone_27 {
class CallbackBind_14266b860;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b860* m_ptr;
    void (*m_deleter)(CallbackBind_14266b860*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_81(const CallbackBind_14266b860& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_65(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b860.
class CallbackBind_14266b860
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14266b860
bnet_UniquePtr_dtor_6 CallbackBind_14266b860::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_65(bnet_CallbackFactory_Create_81(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_27

// @f4 0x14266b8c0
namespace ns_bnet_CallbackBind_MakePtr_26 {
class CallbackBind_14266b8c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_48
{
public:
    ~bnet_UniquePtr_dtor_48();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b8c0* m_ptr;
    void (*m_deleter)(CallbackBind_14266b8c0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_80(CallbackBind_14266b8c0& source);
bnet_UniquePtr_dtor_48 bnet_impl_UniquePtrFactory_StaticCast_64(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b8c0.
class CallbackBind_14266b8c0
{
public:
    virtual bnet_UniquePtr_dtor_48 MakePtr();
};

// src: PDB 1.10.155 0x14266b8c0
bnet_UniquePtr_dtor_48 CallbackBind_14266b8c0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_64(bnet_CallbackFactory_Create_80(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_26

// @f4 0x14266b920
namespace ns_bnet_CallbackBind_MakePtr_27 {
class CallbackBind_14266b920;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b920* m_ptr;
    void (*m_deleter)(CallbackBind_14266b920*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_82(CallbackBind_14266b920& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_65(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b920.
class CallbackBind_14266b920
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14266b920
bnet_UniquePtr_dtor_6 CallbackBind_14266b920::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_65(bnet_CallbackFactory_Create_82(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_27

// @f4 0x14266c480
namespace ns_bnet_CallbackBind_ctor_31 {
extern const void* const bnet_CallbackBind_vftable_54[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_54;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_31

// @f4 0x14266c4e0
namespace ns_bnet_CallbackBind_ctor_32 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_54[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266c4e0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266c4e0_Sub1 {
    uint64_t m00;
    _14266c4e0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266c4e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266c4e0_Sub2() : m00(0), m08(0) {}
};

struct _14266c4e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266c4e0_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266c4e0_CallbackBind : public _14266c4e0_Base {
    uint64_t a40;
    _14266c4e0_Sub1 s1;
    uint8_t padA50[8];
    _14266c4e0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266c4e0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266c4e0_Pair fn;

    _14266c4e0_CallbackBind(void* tgt, const _14266c4e0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266c4e0_CallbackBind::_14266c4e0_CallbackBind(void* tgt, const _14266c4e0_Pair* method)
    : _14266c4e0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_54;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_32

// @f4 0x14266c580
namespace ns_bnet_CallbackBind_ctor_33 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_54[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266c580_Sub1 {
    uint64_t m00;
    _14266c580_Sub1() : m00((uint64_t)-1) {}
};

struct _14266c580_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266c580_Sub2() : m00(0), m08(0) {}
};

struct _14266c580_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266c580_Base(const _14266c580_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266c580_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266c580_CallbackWrapper : public _14266c580_Base {
    uint64_t a40;
    _14266c580_Sub1 s1;
    uint8_t padA50[8];
    _14266c580_Sub2 s2;
    uint8_t padA68[0x200];
    _14266c580_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266c580_Tail tail;

    _14266c580_CallbackWrapper(const _14266c580_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266c580_CallbackWrapper::_14266c580_CallbackWrapper(const _14266c580_CallbackWrapper& o)
    : _14266c580_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_54;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_33

// @f4 0x14266c890
namespace ns_bnet_CallbackBind_dtor_28 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_19(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_28

// @f4 0x14266c8a0
namespace ns_bnet_CallbackBind_dtor_29 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_20(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_29

// @f4 0x14266cae0
namespace ns_bnet_CallbackBind_Call_28 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_18(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_28

// @f4 0x14266cb20
namespace ns_bnet_CallbackBind_Call_29 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_19(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_29

// @f4 0x14266cb80
namespace ns_bnet_CallbackBind_Clone_28 {
class CallbackBind_14266cb80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cb80* m_ptr;
    void (*m_deleter)(CallbackBind_14266cb80*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_83(const CallbackBind_14266cb80& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_66(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cb80.
class CallbackBind_14266cb80
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14266cb80
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14266cb80::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_66(bnet_CallbackFactory_Create_83(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_28

// @f4 0x14266cbe0
namespace ns_bnet_CallbackBind_Clone_29 {
class CallbackBind_14266cbe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cbe0* m_ptr;
    void (*m_deleter)(CallbackBind_14266cbe0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_85(const CallbackBind_14266cbe0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_67(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cbe0.
class CallbackBind_14266cbe0
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14266cbe0
bnet_UniquePtr_dtor_6 CallbackBind_14266cbe0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_67(bnet_CallbackFactory_Create_85(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_29

// @f4 0x14266cc40
namespace ns_bnet_CallbackBind_MakePtr_28 {
class CallbackBind_14266cc40;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cc40* m_ptr;
    void (*m_deleter)(CallbackBind_14266cc40*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_84(CallbackBind_14266cc40& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_66(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cc40.
class CallbackBind_14266cc40
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14266cc40
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14266cc40::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_66(bnet_CallbackFactory_Create_84(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_28

// @f4 0x14266cca0
namespace ns_bnet_CallbackBind_MakePtr_29 {
class CallbackBind_14266cca0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cca0* m_ptr;
    void (*m_deleter)(CallbackBind_14266cca0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_86(CallbackBind_14266cca0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_67(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cca0.
class CallbackBind_14266cca0
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14266cca0
bnet_UniquePtr_dtor_6 CallbackBind_14266cca0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_67(bnet_CallbackFactory_Create_86(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_29

// @f4 0x14266d420
namespace ns_bnet_CallbackBind_ctor_34 {
extern const void* const bnet_CallbackBind_vftable_56[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_56;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_34

// @f4 0x14266d480
namespace ns_bnet_CallbackBind_ctor_35 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_56[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266d480_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266d480_Sub1 {
    uint64_t m00;
    _14266d480_Sub1() : m00((uint64_t)-1) {}
};

struct _14266d480_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266d480_Sub2() : m00(0), m08(0) {}
};

struct _14266d480_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266d480_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266d480_CallbackBind : public _14266d480_Base {
    uint64_t a40;
    _14266d480_Sub1 s1;
    uint8_t padA50[8];
    _14266d480_Sub2 s2;
    uint8_t padA68[0x200];
    _14266d480_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266d480_Pair fn;

    _14266d480_CallbackBind(void* tgt, const _14266d480_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266d480_CallbackBind::_14266d480_CallbackBind(void* tgt, const _14266d480_Pair* method)
    : _14266d480_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_56;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_35

// @f4 0x14266d520
namespace ns_bnet_CallbackBind_ctor_36 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_56[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266d520_Sub1 {
    uint64_t m00;
    _14266d520_Sub1() : m00((uint64_t)-1) {}
};

struct _14266d520_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266d520_Sub2() : m00(0), m08(0) {}
};

struct _14266d520_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266d520_Base(const _14266d520_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266d520_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266d520_CallbackWrapper : public _14266d520_Base {
    uint64_t a40;
    _14266d520_Sub1 s1;
    uint8_t padA50[8];
    _14266d520_Sub2 s2;
    uint8_t padA68[0x200];
    _14266d520_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266d520_Tail tail;

    _14266d520_CallbackWrapper(const _14266d520_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266d520_CallbackWrapper::_14266d520_CallbackWrapper(const _14266d520_CallbackWrapper& o)
    : _14266d520_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_56;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_36

// @f4 0x14266d7f0
namespace ns_bnet_CallbackBind_dtor_30 {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

void bnet_SessionAuthResult_dtor(SessionAuthResult* result);

class SessionAuthResult
{
public:
    ~SessionAuthResult() { bnet_SessionAuthResult_dtor(this); }

    void* pBuffer;
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    void* unk08;
    void* unk10;
};

template <class R, class I>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();

    R result;
};

// src: RTTI
template <>
Callback<SessionAuthResult, HttpResponseInfo>::~Callback()
{
}

} // namespace bnet
}   // namespace ns_bnet_CallbackBind_dtor_30

// @f4 0x14266d920
namespace ns_bnet_CallbackBind_Call_30 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_20(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_30

// @f4 0x14266d980
namespace ns_bnet_CallbackBind_Clone_30 {
class CallbackBind_14266d980;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266d980* m_ptr;
    void (*m_deleter)(CallbackBind_14266d980*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_87(const CallbackBind_14266d980& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_68(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266d980.
class CallbackBind_14266d980
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14266d980
bnet_UniquePtr_dtor_6 CallbackBind_14266d980::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_68(bnet_CallbackFactory_Create_87(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_30

// @f4 0x14266d9e0
namespace ns_bnet_CallbackBind_MakePtr_30 {
class CallbackBind_14266d9e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266d9e0* m_ptr;
    void (*m_deleter)(CallbackBind_14266d9e0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_88(CallbackBind_14266d9e0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_68(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266d9e0.
class CallbackBind_14266d9e0
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14266d9e0
bnet_UniquePtr_dtor_6 CallbackBind_14266d9e0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_68(bnet_CallbackFactory_Create_88(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_30

// @f4 0x14266dee0
namespace ns_bnet_CallbackBind_ctor_37 {
extern const void* const bnet_CallbackBind_vftable_57[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_57;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_37

// @f4 0x14266df40
namespace ns_bnet_CallbackBind_ctor_38 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_57[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266df40_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266df40_Sub1 {
    uint64_t m00;
    _14266df40_Sub1() : m00((uint64_t)-1) {}
};

struct _14266df40_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266df40_Sub2() : m00(0), m08(0) {}
};

struct _14266df40_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266df40_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266df40_CallbackBind : public _14266df40_Base {
    uint64_t a40;
    _14266df40_Sub1 s1;
    uint8_t padA50[8];
    _14266df40_Sub2 s2;
    uint8_t padA68[0x200];
    _14266df40_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266df40_Pair fn;

    _14266df40_CallbackBind(void* tgt, const _14266df40_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266df40_CallbackBind::_14266df40_CallbackBind(void* tgt, const _14266df40_Pair* method)
    : _14266df40_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_57;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_38

// @f4 0x14266dfe0
namespace ns_bnet_CallbackBind_ctor_39 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_57[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266dfe0_Sub1 {
    uint64_t m00;
    _14266dfe0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266dfe0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266dfe0_Sub2() : m00(0), m08(0) {}
};

struct _14266dfe0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266dfe0_Base(const _14266dfe0_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266dfe0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266dfe0_CallbackWrapper : public _14266dfe0_Base {
    uint64_t a40;
    _14266dfe0_Sub1 s1;
    uint8_t padA50[8];
    _14266dfe0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266dfe0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266dfe0_Tail tail;

    _14266dfe0_CallbackWrapper(const _14266dfe0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266dfe0_CallbackWrapper::_14266dfe0_CallbackWrapper(const _14266dfe0_CallbackWrapper& o)
    : _14266dfe0_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_57;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_39

// @f4 0x14266e290
namespace ns_bnet_CallbackBind_dtor_31 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_21(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_31

// @f4 0x14266e3c0
namespace ns_bnet_CallbackBind_Call_31 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_21(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_31

// @f4 0x14266e420
namespace ns_bnet_CallbackBind_Clone_31 {
class CallbackBind_14266e420;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266e420* m_ptr;
    void (*m_deleter)(CallbackBind_14266e420*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_89(const CallbackBind_14266e420& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_69(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266e420.
class CallbackBind_14266e420
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14266e420
bnet_UniquePtr_dtor_6 CallbackBind_14266e420::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_69(bnet_CallbackFactory_Create_89(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_31

// @f4 0x14266e480
namespace ns_bnet_CallbackBind_MakePtr_31 {
class CallbackBind_14266e480;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266e480* m_ptr;
    void (*m_deleter)(CallbackBind_14266e480*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_90(CallbackBind_14266e480& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_69(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266e480.
class CallbackBind_14266e480
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14266e480
bnet_UniquePtr_dtor_6 CallbackBind_14266e480::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_69(bnet_CallbackFactory_Create_90(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_31

// @f4 0x14266e960
namespace ns_bnet_CallbackBind_ctor_40 {
extern const void* const bnet_CallbackBind_vftable_58[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_58;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_40

// @f4 0x14266e9c0
namespace ns_bnet_CallbackBind_ctor_41 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_58[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266e9c0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266e9c0_Sub1 {
    uint64_t m00;
    _14266e9c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266e9c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266e9c0_Sub2() : m00(0), m08(0) {}
};

struct _14266e9c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266e9c0_Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266e9c0_CallbackBind : public _14266e9c0_Base {
    uint64_t a40;
    _14266e9c0_Sub1 s1;
    uint8_t padA50[8];
    _14266e9c0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266e9c0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266e9c0_Pair fn;

    _14266e9c0_CallbackBind(void* tgt, const _14266e9c0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266e9c0_CallbackBind::_14266e9c0_CallbackBind(void* tgt, const _14266e9c0_Pair* method)
    : _14266e9c0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_58;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_41

// @f4 0x14266ea60
namespace ns_bnet_CallbackBind_ctor_42 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_58[];
    void __fastcall bnet_SessionAuthResult_ctor_void(void* p);
}

struct _14266ea60_Sub1 {
    uint64_t m00;
    _14266ea60_Sub1() : m00((uint64_t)-1) {}
};

struct _14266ea60_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266ea60_Sub2() : m00(0), m08(0) {}
};

struct _14266ea60_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266ea60_Base(const _14266ea60_Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_void(inner18);
    }
};

struct _14266ea60_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266ea60_CallbackWrapper : public _14266ea60_Base {
    uint64_t a40;
    _14266ea60_Sub1 s1;
    uint8_t padA50[8];
    _14266ea60_Sub2 s2;
    uint8_t padA68[0x200];
    _14266ea60_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266ea60_Tail tail;

    _14266ea60_CallbackWrapper(const _14266ea60_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266ea60_CallbackWrapper::_14266ea60_CallbackWrapper(const _14266ea60_CallbackWrapper& o)
    : _14266ea60_Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackBind_vftable_58;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_42

// @f4 0x14266ed10
namespace ns_bnet_CallbackBind_dtor_32 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_22(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_32

// @f4 0x14266ee40
namespace ns_bnet_CallbackBind_Call_32 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_22(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_32

// @f4 0x14266eea0
namespace ns_bnet_CallbackBind_Clone_32 {
class CallbackBind_14266eea0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266eea0* m_ptr;
    void (*m_deleter)(CallbackBind_14266eea0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_91(const CallbackBind_14266eea0& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_70(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266eea0.
class CallbackBind_14266eea0
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x14266eea0
bnet_UniquePtr_dtor_6 CallbackBind_14266eea0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_70(bnet_CallbackFactory_Create_91(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_32

// @f4 0x14266ef00
namespace ns_bnet_CallbackBind_MakePtr_32 {
class CallbackBind_14266ef00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266ef00* m_ptr;
    void (*m_deleter)(CallbackBind_14266ef00*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_92(CallbackBind_14266ef00& source);
bnet_UniquePtr_dtor_6 bnet_impl_UniquePtrFactory_StaticCast_70(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266ef00.
class CallbackBind_14266ef00
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x14266ef00
bnet_UniquePtr_dtor_6 CallbackBind_14266ef00::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_70(bnet_CallbackFactory_Create_92(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_32

// @f4 0x14266f960
namespace ns_bnet_CallbackBind_dtor_33 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_23(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_33

// @f4 0x14266fb10
namespace ns_bnet_CallbackBind_Call_33 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_23(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_33

// @f4 0x14266fb70
namespace ns_bnet_CallbackBind_Clone_33 {
class CallbackBind_14266fb70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266fb70* m_ptr;
    void (*m_deleter)(CallbackBind_14266fb70*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_93(const CallbackBind_14266fb70& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_71(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266fb70.
class CallbackBind_14266fb70
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14266fb70
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14266fb70::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_71(bnet_CallbackFactory_Create_93(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_33

// @f4 0x14266fd10
namespace ns_bnet_CallbackBind_MakePtr_33 {
class CallbackBind_14266fd10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266fd10* m_ptr;
    void (*m_deleter)(CallbackBind_14266fd10*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_94(CallbackBind_14266fd10& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_71(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266fd10.
class CallbackBind_14266fd10
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14266fd10
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_14266fd10::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_71(bnet_CallbackFactory_Create_94(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_33

// @f4 0x142688bb0
namespace ns_bnet_CallbackBind_dtor_34 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_24(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_34

// @f4 0x142688bc0
namespace ns_bnet_CallbackBind_dtor_35 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_35

// @f4 0x1426893a0
namespace ns_bnet_CallbackBind_Call_34 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_24(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_34

// @f4 0x1426893e0
namespace ns_bnet_CallbackBind_Call_35 {
// bnet_CallbackBind_Call_25: virtual slot 1 of CallbackBind<Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>, UgcMtxPurchaseFlow>.
// // src: RTTI (owner string in pack.json)

namespace bnet {
struct Slots { void* arg; void* out; };
typedef void (__cdecl *Fn0)(void*) throw(...);
typedef void (__cdecl *Fn1)(void*, void*, void*, void*, void*) throw(...);
struct FnGuard {
    void* arg;
    Fn0 fn;
    ~FnGuard() throw(...) { if (fn) fn(0); }
};
class CallbackBind {
public:
    void*       m_ptr8;
    char        m_flag;
    char        m_pad11[0x7];
    void*       m_arg;
    Fn0         m_fn;
    void*       m_ptr28;
    char        m_out30;
    char        m_pad31[0x427];
    void*       m_table458;
    Fn1         m_vfn460;
    int         m_idx468;
    virtual void Invoke();
};
void CallbackBind::Invoke()
{
    void* ptr28 = m_ptr28;
    if (!m_flag)
    {
        FnGuard g;
        Fn0 fn = m_fn;
        m_fn = 0;
        g.fn = fn;
        void* arg = m_arg;
        m_arg = 0;
        g.arg = arg;
        if (g.fn) g.fn(g.arg);
    }
    void* target = (char*)m_table458 + (int64_t)(int)m_idx468;
    void* p8 = m_ptr8;
    Slots s = { &m_arg, &m_out30 };
    m_vfn460(target, p8, s.arg, ptr28, s.out);
}
}
}   // namespace ns_bnet_CallbackBind_Call_35

// @f4 0x1426894f0
namespace ns_bnet_CallbackBind_Clone_34 {
class CallbackBind_1426894f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426894f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426894f0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_95(const CallbackBind_1426894f0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_76(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426894f0.
class CallbackBind_1426894f0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426894f0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_1426894f0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_76(bnet_CallbackFactory_Create_95(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_34

// @f4 0x142689550
namespace ns_bnet_CallbackBind_Clone_35 {
class CallbackBind_142689550;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSCreationClubManager_3
{
public:
    ~bnet_UniquePtr_dtor_BSCreationClubManager_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142689550* m_ptr;
    void (*m_deleter)(CallbackBind_142689550*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_97(const CallbackBind_142689550& source);
bnet_UniquePtr_dtor_BSCreationClubManager_3 bnet_impl_UniquePtrFactory_StaticCast_77(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142689550.
class CallbackBind_142689550
{
public:
    virtual bnet_UniquePtr_dtor_BSCreationClubManager_3 Clone() const;
};

// src: PDB 1.10.155 0x142689550
bnet_UniquePtr_dtor_BSCreationClubManager_3 CallbackBind_142689550::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_77(bnet_CallbackFactory_Create_97(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_35

// @f4 0x142689790
namespace ns_bnet_CallbackBind_MakePtr_34 {
class CallbackBind_142689790;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142689790* m_ptr;
    void (*m_deleter)(CallbackBind_142689790*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_96(CallbackBind_142689790& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_76(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142689790.
class CallbackBind_142689790
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142689790
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142689790::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_76(bnet_CallbackFactory_Create_96(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_34

// @f4 0x1426897f0
namespace ns_bnet_CallbackBind_MakePtr_35 {
class CallbackBind_1426897f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSCreationClubManager_3
{
public:
    ~bnet_UniquePtr_dtor_BSCreationClubManager_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426897f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426897f0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_98(CallbackBind_1426897f0& source);
bnet_UniquePtr_dtor_BSCreationClubManager_3 bnet_impl_UniquePtrFactory_StaticCast_77(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426897f0.
class CallbackBind_1426897f0
{
public:
    virtual bnet_UniquePtr_dtor_BSCreationClubManager_3 MakePtr();
};

// src: PDB 1.10.155 0x1426897f0
bnet_UniquePtr_dtor_BSCreationClubManager_3 CallbackBind_1426897f0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_77(bnet_CallbackFactory_Create_98(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_35

// @f4 0x1426bac20
namespace ns_bnet_CallbackBind_dtor_36 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_36

// @f4 0x1426bae60
namespace ns_bnet_CallbackBind_Call_36 {
typedef void (*ChunkDeleter)(void* chunk);

struct FileChunkPtr
{
    void* chunk;
    ChunkDeleter deleter;

    FileChunkPtr() : chunk(0), deleter(0) {}
    __forceinline void Take(FileChunkPtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.chunk;
        other.chunk = 0;
        chunk = takenPtr;
    }
    ~FileChunkPtr()
    {
        if (deleter)
            deleter(chunk);
    }
    void Reset()
    {
        if (deleter)
            deleter(chunk);
        chunk = 0;
    }
};

typedef void (*ResultHandler)(void* context, void* request, FileChunkPtr* chunk, void* responseInfo, void* document);

struct LegalDocumentCallbackBind
{
    void* vtable;
    void* request;
    bool cancelled;
    FileChunkPtr chunk;
    void* responseInfo;
    char document[0x428];
    void* handlerContext;
    ResultHandler handler;

    void bnet_CallbackBind_Call_26();
};

void LegalDocumentCallbackBind::bnet_CallbackBind_Call_26()
{
    void* info = responseInfo;
    if (!cancelled)
    {
        FileChunkPtr discarded;
        discarded.Take(chunk);
        discarded.Reset();
    }
    handler(handlerContext, request, &chunk, info, document);
}
}   // namespace ns_bnet_CallbackBind_Call_36

// @f4 0x1426baef0
namespace ns_bnet_CallbackBind_Clone_36 {
class CallbackBind_1426baef0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_4
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426baef0* m_ptr;
    void (*m_deleter)(CallbackBind_1426baef0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_99(const CallbackBind_1426baef0& source);
bnet_UniquePtr_dtor_BSModsManager_4 bnet_impl_UniquePtrFactory_StaticCast_85(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426baef0.
class CallbackBind_1426baef0
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_4 Clone() const;
};

// src: PDB 1.10.155 0x1426baef0
bnet_UniquePtr_dtor_BSModsManager_4 CallbackBind_1426baef0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_85(bnet_CallbackFactory_Create_99(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_36

// @f4 0x1426bb260
namespace ns_bnet_CallbackBind_MakePtr_36 {
class CallbackBind_1426bb260;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_4
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bb260* m_ptr;
    void (*m_deleter)(CallbackBind_1426bb260*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_100(CallbackBind_1426bb260& source);
bnet_UniquePtr_dtor_BSModsManager_4 bnet_impl_UniquePtrFactory_StaticCast_85(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426bb260.
class CallbackBind_1426bb260
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_4 MakePtr();
};

// src: PDB 1.10.155 0x1426bb260
bnet_UniquePtr_dtor_BSModsManager_4 CallbackBind_1426bb260::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_85(bnet_CallbackFactory_Create_100(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_36

// @f4 0x1426be260
namespace ns_bnet_CallbackBind_ctor_43 {
struct Object
{
	void** pVtable;
	char pad08[0x488];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

struct Source
{
	char pad00[0x490];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

void bnet_Callback_ctor(Object* apThis, Source* apOther);
extern void* bnet_CallbackBind_vftable_65[];

Object* bnet_CallbackBind_ctor_16(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor(apThis, apOther);
	apThis->pVtable = bnet_CallbackBind_vftable_65;
	apThis->u490 = apOther->u490;
	apThis->u498 = apOther->u498;
	apThis->u4a0 = apOther->u4a0;
	return apThis;
}
}   // namespace ns_bnet_CallbackBind_ctor_43

// @f4 0x1426bec50
namespace ns_bnet_CallbackBind_dtor_37 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::~Callback
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bec50;

void bnet_CallbackBind_dtor_25(Callback_1426bec50* p)
{
    p->Callback_1426bec50::~Callback();
}
}   // namespace ns_bnet_CallbackBind_dtor_37

// @f4 0x1426beca0
namespace ns_bnet_CallbackBind_dtor_38 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_38

// @f4 0x1426becf0
namespace ns_bnet_CallbackBind_dtor_39 {
struct CallbackBase {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase() {}
};

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_39

// @f4 0x1426bfb10
namespace ns_bnet_CallbackBind_Call_37 {
struct HttpResponseInfo
{
    uint8_t data[0x48];
};

struct ResponseBody
{
    uint8_t data[0x428];
};

struct RequestHandle;
struct ResponseText;

class FlowBase
{
public:
    virtual ~FlowBase();
};

class FlowListener
{
public:
    virtual ~FlowListener();
};

// Login flow that receives HTTP responses.
class AuthenticationFlow : public FlowBase, public FlowListener
{
};

typedef void (AuthenticationFlow::*ResponseHandler)(RequestHandle* request, HttpResponseInfo* info, ResponseText* text,
                                                     ResponseBody* body);

// Callback bound to a flow member: stores the response and forwards it when invoked.
class BoundResponseCallback
{
public:
    virtual ~BoundResponseCallback();
    virtual void bnet_CallbackBind_Call_27();

    RequestHandle* request;    // 0x08
    bool prepared;             // 0x10
    uint8_t pad11[7];
    HttpResponseInfo info;     // 0x18
    ResponseText* text;        // 0x60
    ResponseBody body;         // 0x68
    AuthenticationFlow* flow;  // 0x490
    ResponseHandler handler;   // 0x498
};

void bnet_Callback_DefaultData_8(BoundResponseCallback* callback);

// Prepares the stored response if needed, then calls the bound member of the flow with it.
void BoundResponseCallback::bnet_CallbackBind_Call_27()
{
    ResponseText* responseText = text;
    if (!prepared)
        bnet_Callback_DefaultData_8(this);
    (flow->*handler)(request, &info, responseText, &body);
}
}   // namespace ns_bnet_CallbackBind_Call_37

// @f4 0x1426bfb60
namespace ns_bnet_CallbackBind_Call_38 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_38

// @f4 0x1426bfbf0
namespace ns_bnet_CallbackBind_Call_39 {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_39

// @f4 0x1426bfca0
namespace ns_bnet_CallbackBind_Clone_37 {
class CallbackBind_1426bfca0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_83
{
public:
    ~bnet_UniquePtr_dtor_83();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfca0* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfca0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_101(const CallbackBind_1426bfca0& source);
bnet_UniquePtr_dtor_83 bnet_impl_UniquePtrFactory_StaticCast_87(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfca0.
class CallbackBind_1426bfca0
{
public:
    virtual bnet_UniquePtr_dtor_83 Clone() const;
};

// src: PDB 1.10.155 0x1426bfca0
bnet_UniquePtr_dtor_83 CallbackBind_1426bfca0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_87(bnet_CallbackFactory_Create_101(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_37

// @f4 0x1426bfd00
namespace ns_bnet_CallbackBind_Clone_38 {
class CallbackBind_1426bfd00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSBNetAccountManager
{
public:
    ~bnet_UniquePtr_dtor_BSBNetAccountManager();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfd00* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfd00*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_103(const CallbackBind_1426bfd00& source);
bnet_UniquePtr_dtor_BSBNetAccountManager bnet_impl_UniquePtrFactory_StaticCast_88(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd00.
class CallbackBind_1426bfd00
{
public:
    virtual bnet_UniquePtr_dtor_BSBNetAccountManager Clone() const;
};

// src: PDB 1.10.155 0x1426bfd00
bnet_UniquePtr_dtor_BSBNetAccountManager CallbackBind_1426bfd00::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_88(bnet_CallbackFactory_Create_103(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_38

// @f4 0x1426bfd60
namespace ns_bnet_CallbackBind_Clone_39 {
class CallbackBind_1426bfd60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_84
{
public:
    ~bnet_UniquePtr_dtor_84();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfd60* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfd60*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_105(const CallbackBind_1426bfd60& source);
bnet_UniquePtr_dtor_84 bnet_impl_UniquePtrFactory_StaticCast_89(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd60.
class CallbackBind_1426bfd60
{
public:
    virtual bnet_UniquePtr_dtor_84 Clone() const;
};

// src: PDB 1.10.155 0x1426bfd60
bnet_UniquePtr_dtor_84 CallbackBind_1426bfd60::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_89(bnet_CallbackFactory_Create_105(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_39

// @f4 0x1426c0120
namespace ns_bnet_CallbackBind_MakePtr_37 {
class CallbackBind_1426c0120;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_83
{
public:
    ~bnet_UniquePtr_dtor_83();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c0120* m_ptr;
    void (*m_deleter)(CallbackBind_1426c0120*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_102(CallbackBind_1426c0120& source);
bnet_UniquePtr_dtor_83 bnet_impl_UniquePtrFactory_StaticCast_87(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0120.
class CallbackBind_1426c0120
{
public:
    virtual bnet_UniquePtr_dtor_83 MakePtr();
};

// src: PDB 1.10.155 0x1426c0120
bnet_UniquePtr_dtor_83 CallbackBind_1426c0120::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_87(bnet_CallbackFactory_Create_102(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_37

// @f4 0x1426c0180
namespace ns_bnet_CallbackBind_MakePtr_38 {
class CallbackBind_1426c0180;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSBNetAccountManager
{
public:
    ~bnet_UniquePtr_dtor_BSBNetAccountManager();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c0180* m_ptr;
    void (*m_deleter)(CallbackBind_1426c0180*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_104(CallbackBind_1426c0180& source);
bnet_UniquePtr_dtor_BSBNetAccountManager bnet_impl_UniquePtrFactory_StaticCast_88(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0180.
class CallbackBind_1426c0180
{
public:
    virtual bnet_UniquePtr_dtor_BSBNetAccountManager MakePtr();
};

// src: PDB 1.10.155 0x1426c0180
bnet_UniquePtr_dtor_BSBNetAccountManager CallbackBind_1426c0180::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_88(bnet_CallbackFactory_Create_104(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_38

// @f4 0x1426c01e0
namespace ns_bnet_CallbackBind_MakePtr_39 {
class CallbackBind_1426c01e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_84
{
public:
    ~bnet_UniquePtr_dtor_84();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c01e0* m_ptr;
    void (*m_deleter)(CallbackBind_1426c01e0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_106(CallbackBind_1426c01e0& source);
bnet_UniquePtr_dtor_84 bnet_impl_UniquePtrFactory_StaticCast_89(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c01e0.
class CallbackBind_1426c01e0
{
public:
    virtual bnet_UniquePtr_dtor_84 MakePtr();
};

// src: PDB 1.10.155 0x1426c01e0
bnet_UniquePtr_dtor_84 CallbackBind_1426c01e0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_89(bnet_CallbackFactory_Create_106(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_39

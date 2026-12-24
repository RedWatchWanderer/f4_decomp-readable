// Functions of bnet/Memory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <atomic>
#include <string.h>
#include <vector>
#include <stdlib.h>
#include <algorithm>
#include <cstring>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <utility>
#include <xutility>
#include <xmemory>
#include <type_traits>
#include <stdexcept>
#include <xmemory0>
#include <stdarg.h>
#include <cstdarg>
#include <stddef.h>

// @f4 0x142658470
namespace ns_bnet_impl_Memory_New_227 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator_address)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_44[];
}

struct _142658470_Sub1 {
    uint64_t m00;
    _142658470_Sub1() : m00((uint64_t)-1) {}
};

struct _142658470_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658470_Sub2() : m00(0), m08(0) {}
};

struct _142658470_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142658470_Sub1 s1;
    uint8_t pad28[8];
    _142658470_Sub2 s2;
    uint8_t pad40[0x200];
    _142658470_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator_address(sz);
    }

    _142658470_Base(_142658470_Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142658470_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658470_CallbackBind : public _142658470_Base {
    _142658470_Tail tail;

    _142658470_CallbackBind(_142658470_CallbackBind& o)
        : _142658470_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_44;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142658470_CallbackBind* Clone();
};

_142658470_CallbackBind* _142658470_CallbackBind::Clone() {
    return new _142658470_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_227

// @f4 0x142658520
namespace ns_bnet_impl_Memory_New_228 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator_address)(size_t);
    extern void* bnet_Callback_vftable_21[];
    extern void* bnet_CallbackBind_vftable_42[];
}

struct _142658520_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142658520_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142658520_Sub1 {
    uint64_t m00;
    _142658520_Sub1() : m00((uint64_t)-1) {}
};

struct _142658520_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658520_Sub2() : m00(0), m08(0) {}
};

struct _142658520_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142658520_Zero3 z;
    _142658520_Sub1 s1;
    uint8_t pad38[8];
    _142658520_Sub2 s2;
    uint8_t pad50[0x200];
    _142658520_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator_address(sz);
    }

    _142658520_Base(const _142658520_Base& o)
        : vtbl(bnet_Callback_vftable_21), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142658520_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658520_CallbackBind : public _142658520_Base {
    _142658520_Tail tail;

    _142658520_CallbackBind(const _142658520_CallbackBind& o)
        : _142658520_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_42;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142658520_CallbackBind* Clone();
};

_142658520_CallbackBind* _142658520_CallbackBind::Clone() {
    return new _142658520_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_228

// @f4 0x1426585d0
namespace ns_bnet_impl_Memory_New_229 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator_address)(size_t);
    extern void* bnet_Callback_vftable_21[];
    extern void* bnet_CallbackBind_vftable_42[];
}

struct _1426585d0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426585d0_MovePair(_1426585d0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426585d0_Sub1 {
    uint64_t m00;
    _1426585d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426585d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426585d0_Sub2() : m00(0), m08(0) {}
};

struct _1426585d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426585d0_MovePair mp;
    uint64_t p28;
    _1426585d0_Sub1 s1;
    uint8_t pad38[8];
    _1426585d0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426585d0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator_address(sz);
    }

    _1426585d0_Base(_1426585d0_Base& o)
        : vtbl(bnet_Callback_vftable_21), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426585d0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426585d0_CallbackBind : public _1426585d0_Base {
    _1426585d0_Tail tail;

    _1426585d0_CallbackBind(_1426585d0_CallbackBind& o)
        : _1426585d0_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_42;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426585d0_CallbackBind* MoveClone();
};

_1426585d0_CallbackBind* _1426585d0_CallbackBind::MoveClone() {
    return new _1426585d0_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_229

// @f4 0x142658690
namespace ns_bnet_impl_Memory_New_230 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_5(void*, void*);

void bnet_impl_Memory_New_208(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_5(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_230

// @f4 0x1426586c0
namespace ns_bnet_impl_Memory_New_231 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_231

// @f4 0x142658750
namespace ns_bnet_impl_Memory_New_232 {
// src: allocation/factory thunk; callee ctor has no decorated name in the symbol map.
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(unsigned long long);

namespace bnet_BeamExternalAuthenticationRequest_ctor { struct Obj {
    Obj(void* a, void* b, int c, void* d);
}; }

void* bnet_impl_Memory_New_209(void* a, void* b, int* c, void* d)
{
    return ::new (bnet_impl_Memory_s_allocator_address(0x22668)) bnet_BeamExternalAuthenticationRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_232

// @f4 0x1426587d0
namespace ns_bnet_impl_Memory_New_233 {
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(unsigned long long);
namespace bnet_SessionExternalAuthRequest_ctor {
struct Stack { unsigned int value; unsigned char flag; };
struct Obj { Obj(void* b, void* c, void* d, unsigned int e, bnet_SessionExternalAuthRequest_ctor::Stack* s, void* g); };
}
// bnet_impl_Memory_New_210: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* bnet_impl_Memory_New_210(void* a1, void* a2, void** a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    bnet_SessionExternalAuthRequest_ctor::Stack s;
    return new (bnet_impl_Memory_s_allocator_address(0x22670)) bnet_SessionExternalAuthRequest_ctor::Obj(
        a1, a2, *a3, *a4, (s.flag = 1, s.value = *a5, &s), a6);
}
}   // namespace ns_bnet_impl_Memory_New_233

// @f4 0x142658880
namespace ns_bnet_impl_Memory_New_234 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

class Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2
{
public:
    Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2* bnet_impl_Memory_New_211(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (bnet_impl_Memory_s_allocator_address(sizeof(Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2))) Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2(*a, b, *c, d, *e, f);
}
}   // namespace ns_bnet_impl_Memory_New_234

// @f4 0x14265a2e0
namespace ns_bnet_impl_Memory_Delete_45 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_45(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_45

// @f4 0x14265a310
namespace ns_bnet_impl_Memory_Deleter_45 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_45(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_45

// @f4 0x14265a3f0
namespace ns_bnet_impl_Memory_New_235 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_6(void*, void*);

void bnet_impl_Memory_New_212(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_6(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_235

// @f4 0x14265a420
namespace ns_bnet_impl_Memory_New_236 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameCodeAuthenticationFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_236

// @f4 0x14265a4b0
namespace ns_bnet_impl_Memory_New_237 {
struct GlobalInfo;
class GameCodeAuthRequest {
public:
    GameCodeAuthRequest(GlobalInfo &, char *, char *, void *);
};
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);

// src: reasoned from the allocation and GameCodeAuthRequest constructor
GameCodeAuthRequest* CreateGameCodeAuthRequest(GlobalInfo & first, char * const& second, char * const& third, void * fourth) {
    void* storage = bnet_impl_Memory_s_allocator_address(140912);
    return new (storage) GameCodeAuthRequest(first, second, third, fourth);
}
}   // namespace ns_bnet_impl_Memory_New_237

// @f4 0x14265aea0
namespace ns_bnet_impl_Memory_Delete_46 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_46(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_46

// @f4 0x14265aed0
namespace ns_bnet_impl_Memory_Delete_47 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_47(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_47

// @f4 0x14265af00
namespace ns_bnet_impl_Memory_Delete_48 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_48(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_48

// @f4 0x14265af30
namespace ns_bnet_impl_Memory_Deleter_46 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_46(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_46

// @f4 0x14265af60
namespace ns_bnet_impl_Memory_Deleter_47 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_47(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_47

// @f4 0x14265af90
namespace ns_bnet_impl_Memory_Deleter_48 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_48(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_48

// @f4 0x14265afc0
namespace ns_bnet_impl_Memory_New_238 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class UnlinkAccountFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::UnlinkAccountFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_213(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator_address(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_238

// @f4 0x14265b060
namespace ns_bnet_impl_Memory_New_239 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_47[];
}

struct _14265b060_Sub1 {
    uint64_t m00;
    _14265b060_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b060_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b060_Sub2() : m00(0), m08(0) {}
};

struct _14265b060_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14265b060_Sub1 s1;
    uint8_t pad28[8];
    _14265b060_Sub2 s2;
    uint8_t pad40[0x200];
    _14265b060_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _14265b060_Base(_14265b060_Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14265b060_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b060_CallbackBind : public _14265b060_Base {
    _14265b060_Tail tail;

    _14265b060_CallbackBind(_14265b060_CallbackBind& o)
        : _14265b060_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_47;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b060_CallbackBind* Clone();
};

_14265b060_CallbackBind* _14265b060_CallbackBind::Clone() {
    return new _14265b060_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_239

// @f4 0x14265b110
namespace ns_bnet_impl_Memory_New_240 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_22[];
    extern void* bnet_CallbackBind_vftable_46[];
}

struct _14265b110_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14265b110_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14265b110_Sub1 {
    uint64_t m00;
    _14265b110_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b110_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b110_Sub2() : m00(0), m08(0) {}
};

struct _14265b110_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14265b110_Zero3 z;
    _14265b110_Sub1 s1;
    uint8_t pad38[8];
    _14265b110_Sub2 s2;
    uint8_t pad50[0x200];
    _14265b110_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _14265b110_Base(const _14265b110_Base& o)
        : vtbl(bnet_Callback_vftable_22), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14265b110_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b110_CallbackBind : public _14265b110_Base {
    _14265b110_Tail tail;

    _14265b110_CallbackBind(const _14265b110_CallbackBind& o)
        : _14265b110_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_46;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b110_CallbackBind* Clone();
};

_14265b110_CallbackBind* _14265b110_CallbackBind::Clone() {
    return new _14265b110_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_240

// @f4 0x14265b1c0
namespace ns_bnet_impl_Memory_New_241 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_22[];
    extern void* bnet_CallbackBind_vftable_46[];
}

struct _14265b1c0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14265b1c0_MovePair(_14265b1c0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14265b1c0_Sub1 {
    uint64_t m00;
    _14265b1c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b1c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b1c0_Sub2() : m00(0), m08(0) {}
};

struct _14265b1c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14265b1c0_MovePair mp;
    uint64_t p28;
    _14265b1c0_Sub1 s1;
    uint8_t pad38[8];
    _14265b1c0_Sub2 s2;
    uint8_t pad50[0x200];
    _14265b1c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _14265b1c0_Base(_14265b1c0_Base& o)
        : vtbl(bnet_Callback_vftable_22), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14265b1c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b1c0_CallbackBind : public _14265b1c0_Base {
    _14265b1c0_Tail tail;

    _14265b1c0_CallbackBind(_14265b1c0_CallbackBind& o)
        : _14265b1c0_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_46;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b1c0_CallbackBind* MoveClone();
};

_14265b1c0_CallbackBind* _14265b1c0_CallbackBind::MoveClone() {
    return new _14265b1c0_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_241

// @f4 0x14265b280
namespace ns_bnet_impl_Memory_New_242 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_AccountUnlinkingRequest_ctor { public: _bnet_AccountUnlinkingRequest_ctor(void*,void*,int,int,void*); };
_bnet_AccountUnlinkingRequest_ctor* bnet_impl_Memory_New_217(void* first,void* const& second,const int& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_AccountUnlinkingRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_242

// @f4 0x14265b310
namespace ns_bnet_impl_Memory_New_243 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

class Object_bnet_TokenUpgradeRequest_ctor
{
public:
    Object_bnet_TokenUpgradeRequest_ctor(void* a, void* b, void* c, uint32_t d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22670];
};

Object_bnet_TokenUpgradeRequest_ctor* bnet_impl_Memory_New_218(void* a, void* b, void* c, const uint32_t* d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_TokenUpgradeRequest_ctor))) Object_bnet_TokenUpgradeRequest_ctor(a, b, c, *d, e);
}
}   // namespace ns_bnet_impl_Memory_New_243

// @f4 0x14265d7a0
namespace ns_bnet_impl_Memory_AllocateInstance_bnet_TwitchAccountInfoResult {
// Allocator slot bound to bnet_impl_Memory_s_allocator.  // src: RTTI (callback types)
typedef void* (*AllocFn)(size_t);
extern AllocFn bnet_impl_Memory_s_allocator;

// Allocates a fixed-size block through the global allocator slot.
void* bnet_impl_Memory_AllocateInstance_bnet_TwitchAccountInfoResult()
{
    return bnet_impl_Memory_s_allocator(0x130);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_bnet_TwitchAccountInfoResult

// @f4 0x14265d7f0
namespace ns_bnet_impl_Memory_Delete_bnet_TwitchAccountInfoResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_TwitchAccountInfoResult_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_TwitchAccountInfoResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_TwitchAccountInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_TwitchAccountInfoResult

// @f4 0x14265d820
namespace ns_bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_TwitchAccountInfoResult_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_TwitchAccountInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult

// @f4 0x14265d850
namespace ns_bnet_impl_Memory_New_bnet_UniquePtr_bnet_TwitchAccountInfoResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct UniqueHandle {
 void* pointer; void(*destroy)(void*);
 UniqueHandle(UniqueHandle& other):pointer(other.pointer),destroy(other.destroy) { other.pointer=0; other.destroy=0; }
 ~UniqueHandle(){if(destroy) destroy(pointer);}
};
class _bnet_TwitchAccountInfoResult_ctor { public: _bnet_TwitchAccountInfoResult_ctor(UniqueHandle); };
_bnet_TwitchAccountInfoResult_ctor* bnet_impl_Memory_New_bnet_UniquePtr_bnet_TwitchAccountInfoResult(UniqueHandle& parameter) { return new(bnet_impl_Memory_s_allocator(0x130)) _bnet_TwitchAccountInfoResult_ctor(parameter); }
}   // namespace ns_bnet_impl_Memory_New_bnet_UniquePtr_bnet_TwitchAccountInfoResult

// @f4 0x14265f290
namespace ns_bnet_impl_Memory_Delete_bnet_SessionValidateResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_SessionValidateResult_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_SessionValidateResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_SessionValidateResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_SessionValidateResult

// @f4 0x14265f2c0
namespace ns_bnet_impl_Memory_Deleter_bnet_SessionValidateResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_SessionValidateResult_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_SessionValidateResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_SessionValidateResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_SessionValidateResult

// @f4 0x14265f2f0
namespace ns_bnet_impl_Memory_New_bnet_SessionValidateResult {
extern void* (*bnet_impl_Memory_s_allocator)(int);

void bnet_SessionValidateResult_ctor(void*);

void bnet_impl_Memory_New_bnet_SessionValidateResult()
{
    void* result = bnet_impl_Memory_s_allocator(672);
    if (result != 0) {
        bnet_SessionValidateResult_ctor(result);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_SessionValidateResult

// @f4 0x1426601e0
namespace ns_bnet_impl_Memory_Delete_bnet_AccountInfoResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_AccountInfoResult_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_AccountInfoResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_AccountInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_AccountInfoResult

// @f4 0x142660210
namespace ns_bnet_impl_Memory_Deleter_bnet_AccountInfoResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_AccountInfoResult_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_AccountInfoResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_AccountInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_AccountInfoResult

// @f4 0x142660240
namespace ns_bnet_impl_Memory_New_bnet_AccountInfoResult {
typedef uint64_t code_t(...);


extern code_t *bnet_impl_Memory_s_allocator;

static __forceinline void Help_1(uint64_t * pu1)
{
    pu1[2] = 0;
    pu1[3] = 0;
}

static __forceinline void Help_2(uint64_t * pu1)
{
    *(uint8_t *)(pu1 + 0xd) = 0;
    pu1[10] = pu1[9];
}

static __forceinline void Help_3(uint64_t *& pu1)
{
    pu1[0x16] = 0;
    *(0x17 + pu1) = 0;
}

uint64_t * bnet_impl_Memory_New_bnet_AccountInfoResult(void)
{

  uint64_t *pu1;

  pu1 = (uint64_t *)(*bnet_impl_Memory_s_allocator)(0x130);
  uint64_t * ret_p2;
  if (pu1 != (uint64_t *)0x0) {
    *pu1 = 0;
    pu1[1] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        pu1_in1[2] = 0;
        pu1_in1[3u] = 0;
    }
    *(bool *)(pu1 + 4) = 0;
    pu1[1] = *pu1;
    pu1[9] = 0;
    *(10 + pu1) = 0;
    pu1[0xb] = 0;
    pu1[0xc] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        *(uint8_t *)(pu1_in1 + 0xd) = 0;
        pu1_in1[10] = pu1_in1[9];
    }
    *(pu1 + 0x15) = 0;
    {
        uint64_t *& pu1_in1 = pu1;
        pu1_in1[0x16] = 0;
        *(0x17 + pu1_in1) = 0;
    }
    pu1[0x18] = 0;
    *(uint8_t *)(0x19 + pu1) = 0;
    pu1[0x16] = pu1[0x15];
    { ret_p2 = pu1; goto exit_p2; }
  }
  ret_p2 = (uint64_t *)0x0;
  exit_p2:
  return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_AccountInfoResult

// @f4 0x142661150
namespace ns_bnet_impl_Memory_Delete_49 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_49(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_49

// @f4 0x142661180
namespace ns_bnet_impl_Memory_Delete_50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_50

// @f4 0x1426611b0
namespace ns_bnet_impl_Memory_Delete_bnet_RetrieveExternalAccountRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_RetrieveExternalAccountRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_RetrieveExternalAccountRequest

// @f4 0x1426611e0
namespace ns_bnet_impl_Memory_Deleter_49 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_49(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_49

// @f4 0x142661210
namespace ns_bnet_impl_Memory_Deleter_50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_50

// @f4 0x142661240
namespace ns_bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest

// @f4 0x1426612f0
namespace ns_bnet_impl_Memory_New_244 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_23[];
    extern void* bnet_CallbackBind_vftable_48[];
}

struct _1426612f0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426612f0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426612f0_Sub1 {
    uint64_t m00;
    _1426612f0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426612f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426612f0_Sub2() : m00(0), m08(0) {}
};

struct _1426612f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426612f0_Zero3 z;
    _1426612f0_Sub1 s1;
    uint8_t pad38[8];
    _1426612f0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426612f0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426612f0_Base(const _1426612f0_Base& o)
        : vtbl(bnet_Callback_vftable_23), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426612f0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426612f0_CallbackBind : public _1426612f0_Base {
    _1426612f0_Tail tail;

    _1426612f0_CallbackBind(const _1426612f0_CallbackBind& o)
        : _1426612f0_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_48;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426612f0_CallbackBind* Clone();
};

_1426612f0_CallbackBind* _1426612f0_CallbackBind::Clone() {
    return new _1426612f0_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_244

// @f4 0x1426613a0
namespace ns_bnet_impl_Memory_New_245 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_23[];
    extern void* bnet_CallbackBind_vftable_48[];
}

struct _1426613a0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426613a0_MovePair(_1426613a0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426613a0_Sub1 {
    uint64_t m00;
    _1426613a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426613a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426613a0_Sub2() : m00(0), m08(0) {}
};

struct _1426613a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426613a0_MovePair mp;
    uint64_t p28;
    _1426613a0_Sub1 s1;
    uint8_t pad38[8];
    _1426613a0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426613a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426613a0_Base(_1426613a0_Base& o)
        : vtbl(bnet_Callback_vftable_23), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426613a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426613a0_CallbackBind : public _1426613a0_Base {
    _1426613a0_Tail tail;

    _1426613a0_CallbackBind(_1426613a0_CallbackBind& o)
        : _1426613a0_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_48;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426613a0_CallbackBind* MoveClone();
};

_1426613a0_CallbackBind* _1426613a0_CallbackBind::MoveClone() {
    return new _1426613a0_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_245

// @f4 0x142661460
namespace ns_bnet_impl_Memory_New_246 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_RetrieveExternalAccountRequest_ctor {
    Callback_bnet_RetrieveExternalAccountRequest_ctor(void* a, void* b, void* c);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_bnet_RetrieveExternalAccountRequest_ctor* bnet_impl_Memory_New_221(void* a, void* b, void* c)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_RetrieveExternalAccountRequest_ctor))) Callback_bnet_RetrieveExternalAccountRequest_ctor(a, b, c);
}
}   // namespace ns_bnet_impl_Memory_New_246

// @f4 0x142662b70
namespace ns_bnet_impl_Memory_Delete_51 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_25(void* apArg1);

void bnet_impl_Memory_Delete_51(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_25(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_51

// @f4 0x142662ba0
namespace ns_bnet_impl_Memory_Deleter_51 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_25(void* apArg1);

void bnet_impl_Memory_Deleter_51(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_25(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_51

// @f4 0x142662da0
namespace ns_bnet_impl_Memory_New_u_int64 {
extern "C" { extern void* (*bnet_impl_Memory_s_allocator)(unsigned int); }
void bnet_impl_FixedVector_resize_6(void* apDst, void* apSrc);

struct Wrapper
{
    void* data;
};

struct NodeStorage
{
    NodeStorage() : f0(0), f1(0), f2(0) {}
    ~NodeStorage();

    void* f0;
    void* f1;
    void* f2;
};
struct Node : NodeStorage
{
    Node(void* src) : f3(0) { bnet_impl_FixedVector_resize_6(this, src); }
    void* f3;
    char remainder[0x2a0];
};

// src: PC_PDB_2019 0x142662da0
Node* bnet_impl_Memory_New_u_int64(Wrapper* apSource)
{
    void* memory = bnet_impl_Memory_s_allocator(0x2c0);
    return new (memory) Node(apSource->data);
}
}   // namespace ns_bnet_impl_Memory_New_u_int64

// @f4 0x142662e10
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_ExternalIdAccountInfo {
// The block deallocator used by both owned groups below.
extern "C" __declspec(dllimport) void bnet_impl_detail_ToValue_ctor_helper(void* block);

// A triple of qwords owned by one allocation group: the block and its two counters.
struct OwnedBlockGroup {
    void* block;
    void* firstCount;
    void* secondCount;
};

// An object holding two independent owned block groups.
struct BlockOwner {
    OwnedBlockGroup firstGroup;
    char separator[0x30];
    OwnedBlockGroup secondGroup;
};

// bnet_impl_Memory_PlacementDelete_bnet_ExternalIdAccountInfo: release both owned block groups of the object.
void bnet_impl_Memory_PlacementDelete_bnet_ExternalIdAccountInfo(BlockOwner* owner) {
    if (owner == nullptr) {
        return;
    }

    if (owner->secondGroup.block != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(owner->secondGroup.block);
        owner->secondGroup.block = nullptr;
        owner->secondGroup.firstCount = nullptr;
        owner->secondGroup.secondCount = nullptr;
    }

    if (owner->firstGroup.block != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(owner->firstGroup.block);
        owner->firstGroup.block = nullptr;
        owner->firstGroup.firstCount = nullptr;
        owner->firstGroup.secondCount = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_ExternalIdAccountInfo

// @f4 0x142662ec0
namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_ExternalIdAccountInfo {
namespace bnet_ExternalIdAccountInfo_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_ExternalIdAccountInfo_ctor::Entitlement* bnet_impl_Memory_PlacementNew_void_bnet_ExternalIdAccountInfo(void* ptr, const bnet_ExternalIdAccountInfo_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_ExternalIdAccountInfo_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_ExternalIdAccountInfo

// @f4 0x1426687f0
namespace ns_bnet_impl_Memory_Delete_52 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_52(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_52

// @f4 0x142668820
namespace ns_bnet_impl_Memory_Deleter_52 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_52(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_52

// @f4 0x142668900
namespace ns_bnet_impl_Memory_New_247 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_7(void*, void*);

void bnet_impl_Memory_New_222(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_7(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_247

// @f4 0x142668930
namespace ns_bnet_impl_Memory_New_248 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_248

// @f4 0x1426689c0
namespace ns_bnet_impl_Memory_New_249 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);
class _bnet_GameAccountLinkRequest_ctor { public: _bnet_GameAccountLinkRequest_ctor(void*,void*,void*,void*,void*); };
_bnet_GameAccountLinkRequest_ctor* bnet_impl_Memory_New_223(void* first,void* second,void* third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator_address(0x22670)) _bnet_GameAccountLinkRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_249

// @f4 0x1426692b0
namespace ns_bnet_impl_Memory_Delete_53 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_53(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_53

// @f4 0x1426692e0
namespace ns_bnet_impl_Memory_Deleter_53 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_53(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_53

// @f4 0x1426693c0
namespace ns_bnet_impl_Memory_New_250 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_8(void*, void*);

void bnet_impl_Memory_New_224(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_8(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_250

// @f4 0x1426693f0
namespace ns_bnet_impl_Memory_New_251 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkConflictResolveFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_251

// @f4 0x142669480
namespace ns_bnet_impl_Memory_New_252 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);

class Object_bnet_GameAccountLinkConflictResolveRequest_ctor
{
public:
    Object_bnet_GameAccountLinkConflictResolveRequest_ctor(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_bnet_GameAccountLinkConflictResolveRequest_ctor* bnet_impl_Memory_New_225(void* a, void* b, void* c, void* d)
{
    return new (bnet_impl_Memory_s_allocator_address(sizeof(Object_bnet_GameAccountLinkConflictResolveRequest_ctor))) Object_bnet_GameAccountLinkConflictResolveRequest_ctor(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_252

// @f4 0x142669d20
namespace ns_bnet_impl_Memory_Delete_54 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_54(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_54

// @f4 0x142669d50
namespace ns_bnet_impl_Memory_Deleter_54 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_54(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_54

// @f4 0x142669e30
namespace ns_bnet_impl_Memory_New_253 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_9(void*, void*);

void bnet_impl_Memory_New_226(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_9(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_253

// @f4 0x142669e60
namespace ns_bnet_impl_Memory_New_254 {
// src: RTTI (vtable and class names from the image's type information)

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkConflictResolveFlow;

// The callback payload; its copy constructor is out of line in the game.
class _bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor
{
public:
    _bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(const _bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor& other);
    virtual ~_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor();

private:
    char m_payload[0xe68];
};

template <class Result, class Info>
class Callback;

template <class Bound, class Bind>
class CallbackBind : public _bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor
{
public:
    CallbackBind(const CallbackBind& other)
        : _bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(other), m_boundObject(other.m_boundObject),
          m_boundHandler(other.m_boundHandler), m_boundExtra(other.m_boundExtra) {}
    virtual ~CallbackBind();

    static void* operator new(size_t bytes, void* where) { return where; }
    static void operator delete(void* memory, void* where) {}

private:
    void* m_boundObject;    // 0xe70
    void* m_boundHandler;   // 0xe78
    void* m_boundExtra;     // 0xe80
};

} // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>,
                           bnet::GameAccountExternalLinkConflictResolveFlow> ExternalLinkCallback;

ExternalLinkCallback* bnet_impl_Memory_New_227(const ExternalLinkCallback& value)
{
    ExternalLinkCallback* object = (ExternalLinkCallback*)bnet_impl_Memory_s_allocator_address(sizeof(ExternalLinkCallback));
    return new (object) ExternalLinkCallback(value);
}
}   // namespace ns_bnet_impl_Memory_New_254

// @f4 0x142669ef0
namespace ns_bnet_impl_Memory_New_255 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);

class Object_bnet_GameAccountExternalLinkConflictResolveRequest_ctor
{
public:
    Object_bnet_GameAccountExternalLinkConflictResolveRequest_ctor(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_bnet_GameAccountExternalLinkConflictResolveRequest_ctor* bnet_impl_Memory_New_228(void* a, void* b, void* c, void* d)
{
    return new (bnet_impl_Memory_s_allocator_address(sizeof(Object_bnet_GameAccountExternalLinkConflictResolveRequest_ctor))) Object_bnet_GameAccountExternalLinkConflictResolveRequest_ctor(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_255

// @f4 0x14266a840
namespace ns_bnet_impl_Memory_Delete_55 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_55(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_55

// @f4 0x14266a870
namespace ns_bnet_impl_Memory_Delete_56 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_56(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_56

// @f4 0x14266a8a0
namespace ns_bnet_impl_Memory_Deleter_55 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_55(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_55

// @f4 0x14266a8d0
namespace ns_bnet_impl_Memory_Deleter_56 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_56(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_56

// @f4 0x14266a9b0
namespace ns_bnet_impl_Memory_New_256 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator_address)(size_t);
    extern void* bnet_Callback_vftable_21[];
    extern void* bnet_CallbackBind_vftable_52[];
}

struct _14266a9b0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14266a9b0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14266a9b0_Sub1 {
    uint64_t m00;
    _14266a9b0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266a9b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266a9b0_Sub2() : m00(0), m08(0) {}
};

struct _14266a9b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14266a9b0_Zero3 z;
    _14266a9b0_Sub1 s1;
    uint8_t pad38[8];
    _14266a9b0_Sub2 s2;
    uint8_t pad50[0x200];
    _14266a9b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator_address(sz);
    }

    _14266a9b0_Base(const _14266a9b0_Base& o)
        : vtbl(bnet_Callback_vftable_21), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14266a9b0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266a9b0_CallbackBind : public _14266a9b0_Base {
    _14266a9b0_Tail tail;

    _14266a9b0_CallbackBind(const _14266a9b0_CallbackBind& o)
        : _14266a9b0_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_52;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266a9b0_CallbackBind* Clone();
};

_14266a9b0_CallbackBind* _14266a9b0_CallbackBind::Clone() {
    return new _14266a9b0_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_256

// @f4 0x14266aa60
namespace ns_bnet_impl_Memory_New_257 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator_address)(size_t);
    extern void* bnet_Callback_vftable_21[];
    extern void* bnet_CallbackBind_vftable_52[];
}

struct _14266aa60_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14266aa60_MovePair(_14266aa60_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14266aa60_Sub1 {
    uint64_t m00;
    _14266aa60_Sub1() : m00((uint64_t)-1) {}
};

struct _14266aa60_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266aa60_Sub2() : m00(0), m08(0) {}
};

struct _14266aa60_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14266aa60_MovePair mp;
    uint64_t p28;
    _14266aa60_Sub1 s1;
    uint8_t pad38[8];
    _14266aa60_Sub2 s2;
    uint8_t pad50[0x200];
    _14266aa60_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator_address(sz);
    }

    _14266aa60_Base(_14266aa60_Base& o)
        : vtbl(bnet_Callback_vftable_21), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14266aa60_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266aa60_CallbackBind : public _14266aa60_Base {
    _14266aa60_Tail tail;

    _14266aa60_CallbackBind(_14266aa60_CallbackBind& o)
        : _14266aa60_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_52;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266aa60_CallbackBind* MoveClone();
};

_14266aa60_CallbackBind* _14266aa60_CallbackBind::MoveClone() {
    return new _14266aa60_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_257

// @f4 0x14266ab20
namespace ns_bnet_impl_Memory_New_258 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_11(void*, void*);

void bnet_impl_Memory_New_231(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_11(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_258

// @f4 0x14266ab50
namespace ns_bnet_impl_Memory_New_259 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountUserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountUserCredentialsAuthenticationFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_259

// @f4 0x14266abe0
namespace ns_bnet_impl_Memory_New_260 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _bnet_BeamUserCredentialsAuthenticationRequest_ctor { public: _bnet_BeamUserCredentialsAuthenticationRequest_ctor(void*,void*,void*,int,void*); };
_bnet_BeamUserCredentialsAuthenticationRequest_ctor* bnet_impl_Memory_New_232(void* first,void* const& second,void* const& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator_address(0x22668)) _bnet_BeamUserCredentialsAuthenticationRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_260

// @f4 0x14266ac70
namespace ns_bnet_impl_Memory_New_261 {
class Obj_bnet_GameAccountAuthenticationRequest_ctor
{
public:
    Obj_bnet_GameAccountAuthenticationRequest_ctor(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22670];
};

extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);

Obj_bnet_GameAccountAuthenticationRequest_ctor* bnet_impl_Memory_New_233(void* a1, void* const& a2, void* const& a3, const uint32_t& a4, void* a5)
{
    return new (bnet_impl_Memory_s_allocator_address(sizeof(Obj_bnet_GameAccountAuthenticationRequest_ctor))) Obj_bnet_GameAccountAuthenticationRequest_ctor(a1, a2, a3, a4, a5);
}
}   // namespace ns_bnet_impl_Memory_New_261

// @f4 0x14266bcb0
namespace ns_bnet_impl_Memory_Delete_57 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_57(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_57

// @f4 0x14266bce0
namespace ns_bnet_impl_Memory_Delete_58 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_58(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_58

// @f4 0x14266bd10
namespace ns_bnet_impl_Memory_Deleter_57 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_57(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_57

// @f4 0x14266bd40
namespace ns_bnet_impl_Memory_Deleter_58 {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// src: reasoned name (runs the object's destructor, then frees it through the installed free hook)
void DestroyHookedObject(HookedObject* object)
{
    if (object) {
        object->Destroy(0);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_58

// @f4 0x14266be80
namespace ns_bnet_impl_Memory_New_262 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class GameAccountExternalAuthenticationFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::GameAccountExternalAuthenticationFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_234(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator_address(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_262

// @f4 0x14266bf20
namespace ns_bnet_impl_Memory_New_263 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator_address)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_55[];
}

struct _14266bf20_Sub1 {
    uint64_t m00;
    _14266bf20_Sub1() : m00((uint64_t)-1) {}
};

struct _14266bf20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266bf20_Sub2() : m00(0), m08(0) {}
};

struct _14266bf20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14266bf20_Sub1 s1;
    uint8_t pad28[8];
    _14266bf20_Sub2 s2;
    uint8_t pad40[0x200];
    _14266bf20_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator_address(sz);
    }

    _14266bf20_Base(_14266bf20_Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14266bf20_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266bf20_CallbackBind : public _14266bf20_Base {
    _14266bf20_Tail tail;

    _14266bf20_CallbackBind(_14266bf20_CallbackBind& o)
        : _14266bf20_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_55;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266bf20_CallbackBind* Clone();
};

_14266bf20_CallbackBind* _14266bf20_CallbackBind::Clone() {
    return new _14266bf20_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_263

// @f4 0x14266bfd0
namespace ns_bnet_impl_Memory_New_264 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_12(void*, void*);

void bnet_impl_Memory_New_236(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_12(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_264

// @f4 0x14266c000
namespace ns_bnet_impl_Memory_New_265 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalAuthenticationFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_265

// @f4 0x14266c090
namespace ns_bnet_impl_Memory_New_266 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
namespace bnet_GameAccountExternalAuthRequest_ctor {
struct Stack { unsigned int value; unsigned char flag; };
struct Obj { Obj(void* b, void* c, void* d, unsigned int e, bnet_GameAccountExternalAuthRequest_ctor::Stack* s, void* g); };
}
// bnet_impl_Memory_New_237: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* bnet_impl_Memory_New_237(void* a1, void* a2, void** a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    bnet_GameAccountExternalAuthRequest_ctor::Stack s;
    return new (bnet_impl_Memory_s_allocator(0x22670)) bnet_GameAccountExternalAuthRequest_ctor::Obj(
        a1, a2, *a3, *a4, (s.flag = 1, s.value = *a5, &s), a6);
}
}   // namespace ns_bnet_impl_Memory_New_266

// @f4 0x14266c140
namespace ns_bnet_impl_Memory_New_267 {
class UpdateFirstPartyEntitlementRequest {
public:
    UpdateFirstPartyEntitlementRequest(void *, void *, unsigned int, void *, void *, void *);
};
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UpdateFirstPartyEntitlementRequest constructor
UpdateFirstPartyEntitlementRequest* CreateUpdateFirstPartyEntitlementRequest(void * const& first, void * second, unsigned int const& third, void * fourth, void * const& fifth, void * sixth) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) UpdateFirstPartyEntitlementRequest(first, second, third, fourth, fifth, sixth);
}
}   // namespace ns_bnet_impl_Memory_New_267

// @f4 0x14266d100
namespace ns_bnet_impl_Memory_Delete_59 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_59(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_59

// @f4 0x14266d130
namespace ns_bnet_impl_Memory_Deleter_59 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_58(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_59

// @f4 0x14266d210
namespace ns_bnet_impl_Memory_New_268 {
struct Obj3720;
extern void* (*bnet_impl_Memory_s_allocator_address)(unsigned __int64 size);
Obj3720* bnet_CallbackBind_ctor_13(Obj3720* self, void* arg);

Obj3720* bnet_impl_Memory_New_238(void* arg)
{
    Obj3720* mem = (Obj3720*)bnet_impl_Memory_s_allocator_address(0xe88);
    if (mem) {
        return bnet_CallbackBind_ctor_13(mem, arg);
    }
    return 0;
}
}   // namespace ns_bnet_impl_Memory_New_268

// @f4 0x14266d240
namespace ns_bnet_impl_Memory_New_269 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_269

// @f4 0x14266d2d0
namespace ns_bnet_impl_Memory_New_270 {
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(unsigned long long);

namespace bnet_GameAccountExternalLinkRequest_ctor {
struct Stack {
    unsigned int value;
    unsigned char flag;
};
struct Obj {
    Obj(void* a, void* b, void* c, unsigned int d, Stack* e, void* f);
};
}

// bnet_impl_Memory_New_239: allocate an object from the big-object allocator and construct
// it in place, forwarding the caller's arguments plus a small settings temp.
// src: reasoned from the allocator call and constructor forwarding sequence.
void* bnet_impl_Memory_New_239(void* a, void* b, void* c, unsigned int* d, unsigned int* e, void* f)
{
    bnet_GameAccountExternalLinkRequest_ctor::Stack s;
    bnet_GameAccountExternalLinkRequest_ctor::Obj* o = new (bnet_impl_Memory_s_allocator_address(0x22670))
        bnet_GameAccountExternalLinkRequest_ctor::Obj(a, b, c, *d, (s.flag = 1, s.value = *e, &s), f);
    return o;
}
}   // namespace ns_bnet_impl_Memory_New_270

// @f4 0x14266dbf0
namespace ns_bnet_impl_Memory_Delete_60 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_60(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_60

// @f4 0x14266dc20
namespace ns_bnet_impl_Memory_Deleter_60 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_59(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_60

// @f4 0x14266dd00
namespace ns_bnet_impl_Memory_New_271 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_14(void*, void*);

void bnet_impl_Memory_New_240(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_14(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_271

// @f4 0x14266dd30
namespace ns_bnet_impl_Memory_New_272 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountGameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountGameCodeAuthenticationFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_272

// @f4 0x14266ddc0
namespace ns_bnet_impl_Memory_New_273 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);
class _bnet_Session_GameAccountGameCodeAuthRequest_ctor { public: _bnet_Session_GameAccountGameCodeAuthRequest_ctor(void*,void*,void*,void*); };
_bnet_Session_GameAccountGameCodeAuthRequest_ctor* bnet_impl_Memory_New_241(void* first,void* const& second,void* const& third,void* fourth) {
 return new(bnet_impl_Memory_s_allocator_address(0x22670)) _bnet_Session_GameAccountGameCodeAuthRequest_ctor(first,second,third,fourth);
}
}   // namespace ns_bnet_impl_Memory_New_273

// @f4 0x14266e680
namespace ns_bnet_impl_Memory_Delete_61 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_61(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_61

// @f4 0x14266e6b0
namespace ns_bnet_impl_Memory_Deleter_61 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_60(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_61

// @f4 0x14266e790
namespace ns_bnet_impl_Memory_New_274 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackBind_ctor_15(void*, void*);

void bnet_impl_Memory_New_242(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor_15(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_274

// @f4 0x14266e7c0
namespace ns_bnet_impl_Memory_New_275 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionResumeFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionResumeFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_275

// @f4 0x14266e850
namespace ns_bnet_impl_Memory_New_276 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_SessionResumeRequest_ctor { public: _bnet_SessionResumeRequest_ctor(void*,void*,void*); };
_bnet_SessionResumeRequest_ctor* bnet_impl_Memory_New_243(void* const& first,void* second,void* third) {
 return new(bnet_impl_Memory_s_allocator_address(0x22670)) _bnet_SessionResumeRequest_ctor(first,second,third);
}
}   // namespace ns_bnet_impl_Memory_New_276

// @f4 0x14266f0e0
namespace ns_bnet_impl_Memory_Delete_62 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_62(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_62

// @f4 0x14266f110
namespace ns_bnet_impl_Memory_Deleter_62 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_61(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_62

// @f4 0x14266f1a0
namespace ns_bnet_impl_Memory_New_277 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern const void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* bnet_CallbackBind_vftable_59[];

class NewGameSessionFlow;

struct ResponseId
{
    int64_t value;

    ResponseId() : value(-1) {}
};

// Fixed-capacity text buffer: an empty string on construction.
struct ResponseBody
{
    uint64_t length;
    char text[0x208];

    ResponseBody() : length(0) { text[0] = 0; }
};

struct ResponseHeader
{
    uint64_t length;
    char text[0x200];

    ResponseHeader() : length(0) { text[0] = 0; }
};

// Response details handed to the callback: starts out empty on every copy.
struct ResponseInfo
{
    uint64_t unk00;
    ResponseId unk08;
    uint64_t unk10;
    ResponseBody body;
    ResponseHeader header;

    ResponseInfo() : unk00(0) {}
};

struct ResponseCallback
{
    const void* const* vtable;
    void* context;
    bool enabled;
    ResponseInfo info;

    ResponseCallback(const ResponseCallback& other) : vtable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(other.context), enabled(other.enabled) {}

    static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
    static void operator delete(void* block);
};

// Bound callback: the response callback plus the flow object and member function to call.
struct SessionCallbackBind : ResponseCallback
{
    NewGameSessionFlow* flow;
    void* method;
    uint64_t methodAdjust;

    SessionCallbackBind(const SessionCallbackBind& other) : ResponseCallback(other)
    {
        vtable = bnet_CallbackBind_vftable_59;
        flow = other.flow;
        method = other.method;
        methodAdjust = other.methodAdjust;
    }

    SessionCallbackBind* bnet_impl_Memory_New_244() const;
};

// Copies the bound callback into a new heap block.
SessionCallbackBind* SessionCallbackBind::bnet_impl_Memory_New_244() const
{
    return new SessionCallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_277

// @f4 0x14266f240
namespace ns_bnet_impl_Memory_New_278 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_59[];
}

struct _14266f240_Sub1 {
    uint64_t m00;
    _14266f240_Sub1() : m00((uint64_t)-1) {}
};

struct _14266f240_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266f240_Sub2() : m00(0), m08(0) {}
};

struct _14266f240_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14266f240_Sub1 s1;
    uint8_t pad28[8];
    _14266f240_Sub2 s2;
    uint8_t pad40[0x200];
    _14266f240_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _14266f240_Base(_14266f240_Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14266f240_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266f240_CallbackBind : public _14266f240_Base {
    _14266f240_Tail tail;

    _14266f240_CallbackBind(_14266f240_CallbackBind& o)
        : _14266f240_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_59;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266f240_CallbackBind* Clone();
};

_14266f240_CallbackBind* _14266f240_CallbackBind::Clone() {
    return new _14266f240_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_278

// @f4 0x14266f2f0
namespace ns_bnet_impl_Memory_New_279 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet { namespace EventLog {
struct EventTime {
    int64_t ticks;
};

struct bnet_EventLog_LogEventRequest_ctor_ {
    bnet_EventLog_LogEventRequest_ctor_(const void* context, uint64_t productId, const char* path,
                                 uint64_t eventType, uint64_t reason, EventTime timestamp,
                                 const char* persistentUuid, const char* buid, const void* callback);
};
} }

bnet::EventLog::bnet_EventLog_LogEventRequest_ctor_* bnet_impl_Memory_New_246(
    const void* context, const uint64_t& productId, const char* const& path,
    const uint64_t& eventType, const uint64_t& reason, const bnet::EventLog::EventTime& timestamp,
    const char* const& persistentUuid, const char* const& buid, const void* callback)
{
    return new (bnet_impl_Memory_s_allocator(0x23628)) bnet::EventLog::bnet_EventLog_LogEventRequest_ctor_(
        context, productId, path, eventType, reason, timestamp, persistentUuid, buid, callback);
}
}   // namespace ns_bnet_impl_Memory_New_279

// @f4 0x14266fe50
namespace ns_bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_Entitlements_Item {
extern "C" void bnet_Entitlements_Item_dtor(void* self);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_Entitlements_Item(Container* self)
{
    if (self == nullptr) {
        return;
    }

    uint8_t* begin = self->begin;
    if (begin != nullptr) {
        uint8_t* end = self->end;
        if (begin != end) {
            uint8_t* p = begin;
            do {
                if (p != nullptr) {
                    bnet_Entitlements_Item_dtor(p);
                }
                p += 0x518;
            } while (p != end);
        }
        ((void(*)(void*))bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
    ((void(*)(void*))bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_Entitlements_Item

// @f4 0x14266fed0
namespace ns_bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item {
// Same code as 0x14019c020 (matched). Original name unknown.
void bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_Entitlements_Item();

void bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item(void)
{
    bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_Entitlements_Item();
    return;
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item

// @f4 0x14266fee0
namespace ns_bnet_impl_Memory_New_bnet_impl_Vector_bnet_Entitlements_Item {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
};

// Clears the block's three pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    return block;
}

// Allocates a cleared three-pointer block through the function at 0x1465a34b8.
Block* bnet_impl_Memory_New_bnet_impl_Vector_bnet_Entitlements_Item()
{
    void* memory = bnet_impl_Memory_s_allocator(0x18);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_impl_Vector_bnet_Entitlements_Item

// @f4 0x14266ff30
namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_Entitlements_Item {
namespace bnet_Entitlements_Item_ctor_bnet_Entitlements_Item
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_Entitlements_Item_ctor_bnet_Entitlements_Item::Entitlement* bnet_impl_Memory_PlacementNew_void_bnet_Entitlements_Item(void* ptr, const bnet_Entitlements_Item_ctor_bnet_Entitlements_Item::Entitlement& value)
{
    return ::new (ptr) bnet_Entitlements_Item_ctor_bnet_Entitlements_Item::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_Entitlements_Item

// @f4 0x14267d920
namespace ns_bnet_impl_Memory_PlacementNew_18 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};

namespace _detail {

struct CharVec {
    char* first;
    char* last;
    char* end;

    CharVec() : first(0), last(0), end(0) {}
    ~CharVec();
    void clear() { last = first; }
};

template <class T, int N, bool A, bool B, class Alloc>
class FixedString {
public:
    FixedString(const T* str)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        Append(str);
    }

private:
    void Append(const T* str);

    CharVec vec;
    unsigned long long length;
    T buffer[N];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, true, true, bnet::_impl::StdAllocator<char> > FixedStringA128;

FixedStringA128* bnet_impl_Memory_PlacementNew_18(void* mem, const char** str)
{
    return new (mem) FixedStringA128(*str);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_18

// @f4 0x142684c10
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_Balance {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};

// Frees the object's block (through the function at 0x1465a34c0), then the object.
void bnet_impl_Memory_Delete_bnet_VCCS_Wallet_Balance(Object* object)
{
    if (object) {
        if (object->first) {
            bnet_impl_detail_ToValue_ctor_helper(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_Balance

// @f4 0x142684c50
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};

// Frees the object's block (through the function at 0x1465a34c0), then the object.
void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance(Object* object)
{
    if (object) {
        if (object->first) {
            bnet_impl_detail_ToValue_ctor_helper(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance

// @f4 0x142684c90
namespace ns_bnet_impl_Memory_New_bnet_VCCS_Wallet_Balance {
// src: PC_PDB_2019 0x142684c90 (declaration types; members are read and written at byte offsets)

extern uint8_t* bnet_impl_Memory_s_allocator;

uint64_t bnet_impl_Memory_New_bnet_VCCS_Wallet_Balance()
{
    uint64_t r0;
    r0 = ((uint64_t (*)(uint32_t))bnet_impl_Memory_s_allocator)(0x80);
    if (r0) {
        *(uint64_t*)((uint8_t*)r0 + 0x8) = 0;
        ((uint64_t*)((uint8_t*)r0 + 0x10))[0] = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x20) = 0;
        ((uint8_t*)((uint8_t*)r0 + 0x28))[0] = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x10) = *(uint64_t*)((uint8_t*)r0 + 0x8);
        *(uint32_t*)((uint8_t*)r0 + 0x78) = 0;
    } else {
        r0 = 0;
    }
    return r0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_VCCS_Wallet_Balance

// @f4 0x142685ba0
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_PurchaseResult {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

typedef void (*ReleaseFn)(void*);

static inline void Free(void* p)
{
    ((ReleaseFn)bnet_impl_detail_ToValue_ctor_helper_address)(p);
}

struct Resource
{
    void* value;
    ReleaseFn release;

    ~Resource()
    {
        ReleaseFn fn = release;
        if (fn != 0)
        {
            fn(value);
        }
        value = 0;
    }
};

struct Storage
{
    void* first;
    void* last;
    void* end;

    ~Storage()
    {
        void* p = first;
        if (p != 0)
        {
            Free(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct PurchaseResult
{
    Resource resource;
    Storage storage;
};

void bnet_impl_Memory_Delete_bnet_VCCS_Wallet_PurchaseResult(PurchaseResult* result)
{
    if (result != 0)
    {
        result->~PurchaseResult();
        Free(result);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_PurchaseResult

// @f4 0x142685c10
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

typedef void (*ReleaseFn)(void*);

static inline void Free(void* p)
{
    ((ReleaseFn)bnet_impl_detail_ToValue_ctor_helper_address)(p);
}

struct Resource
{
    void* value;
    ReleaseFn release;

    ~Resource()
    {
        ReleaseFn fn = release;
        if (fn != 0)
        {
            fn(value);
        }
        value = 0;
    }
};

struct Storage
{
    void* first;
    void* last;
    void* end;

    ~Storage()
    {
        void* p = first;
        if (p != 0)
        {
            Free(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct PurchaseResult
{
    Resource resource;
    Storage storage;
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult(PurchaseResult* result)
{
    if (result != 0)
    {
        result->~PurchaseResult();
        Free(result);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult

// @f4 0x142685c80
namespace ns_bnet_impl_Memory_New_bnet_VCCS_Wallet_PurchaseResult {
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);
inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// Nullable pointer member.
struct RawPtr
{
    RawPtr() : p(0) {}
    void* p;
};

// Result flag block at +0x30.
struct PurchaseFlag
{
    PurchaseFlag() : set(false) {}
    bool set;
};

// bnet purchase result: 0x58-byte allocation, first 0x31 bytes initialized.
struct PurchaseResult
{
    PurchaseResult()
    {
        cur = begin;
    }
    RawPtr field00;
    RawPtr field08;
    RawPtr begin;
    RawPtr cur;
    RawPtr end;
    RawPtr cap;
    PurchaseFlag flag;
    uint8_t remainder[0x27];
};

// Allocates and constructs a purchase result through the bnet allocator.
PurchaseResult* bnet_impl_Memory_New_bnet_VCCS_Wallet_PurchaseResult()
{
    void* memory = bnet_impl_Memory_s_allocator(sizeof(PurchaseResult));
    return memory ? new (memory) PurchaseResult : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_VCCS_Wallet_PurchaseResult

// @f4 0x142686ca0
namespace ns_bnet_impl_Memory_Delete_63 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_63(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_63

// @f4 0x142686cd0
namespace ns_bnet_impl_Memory_Delete_64 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_64(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_64

// @f4 0x142686d00
namespace ns_bnet_impl_Memory_Deleter_63 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_62(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_63

// @f4 0x142686d30
namespace ns_bnet_impl_Memory_Deleter_64 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_63(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_64

// @f4 0x142686d80
namespace ns_bnet_impl_Memory_New_280 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class UgcMtxPurchaseFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::UgcMtxPurchaseFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_247(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_280

// @f4 0x142686e20
namespace ns_bnet_impl_Memory_New_281 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_61[];
}

struct _142686e20_Sub1 {
    uint64_t m00;
    _142686e20_Sub1() : m00((uint64_t)-1) {}
};

struct _142686e20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142686e20_Sub2() : m00(0), m08(0) {}
};

struct _142686e20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142686e20_Sub1 s1;
    uint8_t pad28[8];
    _142686e20_Sub2 s2;
    uint8_t pad40[0x200];
    _142686e20_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _142686e20_Base(_142686e20_Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142686e20_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142686e20_CallbackBind : public _142686e20_Base {
    _142686e20_Tail tail;

    _142686e20_CallbackBind(_142686e20_CallbackBind& o)
        : _142686e20_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_61;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142686e20_CallbackBind* Clone();
};

_142686e20_CallbackBind* _142686e20_CallbackBind::Clone() {
    return new _142686e20_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_281

// @f4 0x142686f80
namespace ns_bnet_impl_Memory_New_283 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_13[];
    extern void* bnet_CallbackBind_vftable_60[];
}

struct _142686f80_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142686f80_MovePair(_142686f80_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142686f80_Sub1 {
    uint64_t m00;
    _142686f80_Sub1() : m00((uint64_t)-1) {}
};

struct _142686f80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142686f80_Sub2() : m00(0), m08(0) {}
};

struct _142686f80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142686f80_MovePair mp;
    uint64_t p28;
    _142686f80_Sub1 s1;
    uint8_t pad38[8];
    _142686f80_Sub2 s2;
    uint8_t pad50[0x200];
    _142686f80_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _142686f80_Base(_142686f80_Base& o)
        : vtbl(bnet_Callback_vftable_13), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142686f80_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142686f80_CallbackBind : public _142686f80_Base {
    _142686f80_Tail tail;

    _142686f80_CallbackBind(_142686f80_CallbackBind& o)
        : _142686f80_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_60;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142686f80_CallbackBind* MoveClone();
};

_142686f80_CallbackBind* _142686f80_CallbackBind::MoveClone() {
    return new _142686f80_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_283

// @f4 0x142687040
namespace ns_bnet_impl_Memory_New_284 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace bnet_VCCS_Wallet_PurchaseRequest_ctor {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// bnet_impl_Memory_New_251: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1426110b0 (identical allocation/EH frame and
// disassembly); the third parameter points to an int read into the ctor's arg.
void* bnet_impl_Memory_New_251(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (bnet_impl_Memory_s_allocator(0x22668)) bnet_VCCS_Wallet_PurchaseRequest_ctor::Obj(a1, a2, *a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_284

// @f4 0x1426870c0
namespace ns_bnet_impl_Memory_New_285 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

struct Pair16
{
    void* a;
    void* b;
};

class Object_bnet_Ugc_RefreshEntitlementRequest_ctor
{
public:
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    Object_bnet_Ugc_RefreshEntitlementRequest_ctor(void* p1, void* p2, Pair16 p3, void* p4);
    char data[0x22668];
};

Object_bnet_Ugc_RefreshEntitlementRequest_ctor* bnet_impl_Memory_New_252(void* p1, void* p2, const Pair16& p3, void* p4)
{
    void* memory = bnet_impl_Memory_s_allocator(sizeof(Object_bnet_Ugc_RefreshEntitlementRequest_ctor));
    return new (memory) Object_bnet_Ugc_RefreshEntitlementRequest_ctor(p1, p2, p3, p4);
}
}   // namespace ns_bnet_impl_Memory_New_285

// @f4 0x142687150
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char {
struct OwnedBlock
{
    void* data;
    void* unk08;
    void* unk10;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Memory_PlacementDelete_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char(OwnedBlock* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            bnet_impl_detail_ToValue_ctor_helper(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char

// @f4 0x1426871a0
namespace ns_bnet_impl_Memory_PlacementNew_19 {
struct CharVec {
    char* first;
    char* last;
    char* end;

    CharVec() : first(0), last(0), end(0) {}
    ~CharVec();
    void clear() { last = first; }
};

template <class T, int N>
class FixedString;

void bnet_impl_detail_FixedString_Append_65(FixedString<char, 128>* self, const char* str);

template <class T, int N>
class FixedString {
public:
    FixedString(const T* str)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        bnet_impl_detail_FixedString_Append_65(this, str);
    }

    CharVec vec;
    unsigned long long length;
    T buffer[N];
};

typedef FixedString<char, 128> FixedStringA;

FixedStringA* bnet_impl_Memory_PlacementNew_19(void* mem, const char** str)
{
    return new (mem) FixedStringA(*str);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_19

// @f4 0x142687200
namespace ns_bnet_impl_Memory_PlacementNew_20 {
// A bnet fixed-buffer string; its move constructor is bnet_impl_detail_FixedString_ctor_22.
struct FixedString;

FixedString* bnet_impl_detail_FixedString_ctor_22(FixedString* a_this, FixedString& a_source);

struct FixedString {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString(FixedString&& a_source) { bnet_impl_detail_FixedString_ctor_22(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString* bnet_impl_Memory_PlacementNew_20(void* a_memory, FixedString&& a_source)
{
    return new (a_memory) FixedString(static_cast<FixedString&&>(a_source));
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_20

// @f4 0x14268ad30
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Catalog_Item {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_VCCS_Catalog_Item_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_VCCS_Catalog_Item(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_VCCS_Catalog_Item_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Catalog_Item

// @f4 0x14268ad60
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_VCCS_Catalog_Item_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_VCCS_Catalog_Item_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item

// @f4 0x14268ad90
namespace ns_bnet_impl_Memory_New_bnet_VCCS_Catalog_Item {
extern void* (*bnet_impl_Memory_s_allocator)(int);

void bnet_VCCS_Catalog_Item_ctor_void(void*);

void bnet_impl_Memory_New_bnet_VCCS_Catalog_Item()
{
    void* result = bnet_impl_Memory_s_allocator(0x4bd8);
    if (result != 0) {
        bnet_VCCS_Catalog_Item_ctor_void(result);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_VCCS_Catalog_Item

// @f4 0x14268adc0
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_Catalog_LocalizationData_FieldData {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Vec {
    void* first;
    void* last;
    void* end;
    void Tidy()
    {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Obj {
    Vec a;
    char pad[0x30];
    Vec b;
};

void bnet_impl_Memory_PlacementDelete_bnet_VCCS_Catalog_LocalizationData_FieldData(Obj* self)
{
    if (self) {
        self->b.Tidy();
        self->a.Tidy();
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_Catalog_LocalizationData_FieldData

// @f4 0x14268ae20
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_Fulfillment_Item {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
void bnet_VCCS_Fulfillment_Details_dtor(void* details);

struct Details {
    ~Details() { bnet_VCCS_Fulfillment_Details_dtor(this); }

    uint8_t data[0x258];
};

struct HeapText {
    ~HeapText()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct OwnedObj {
    ~OwnedObj()
    {
        if (flag290)
            flag290 = 0;
    }

    uint64_t unk00;
    HeapText text;        // 008
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Details details;      // 038
    uint8_t flag290;      // 290
};

void bnet_impl_Memory_PlacementDelete_bnet_VCCS_Fulfillment_Item(OwnedObj* obj)
{
    if (obj)
        obj->~OwnedObj();
}

}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_Fulfillment_Item

// @f4 0x14268d550
namespace ns_bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_VCCS_Catalog_Item {
extern "C" void bnet_VCCS_Catalog_Item_dtor(void* self);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_VCCS_Catalog_Item(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    bnet_VCCS_Catalog_Item_dtor(rbx);
                }
                rbx += 0x4bd8;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_VCCS_Catalog_Item

// @f4 0x14268d5d0
namespace ns_bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item {
// Same code as 0x14019c020 (matched). Original name unknown.
void bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_VCCS_Catalog_Item();

void bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item(void)
{
    bnet_impl_Memory_Delete_bnet_impl_Vector_bnet_VCCS_Catalog_Item();
    return;
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item

// @f4 0x14268d730
namespace ns_bnet_impl_Memory_New_bnet_impl_Vector_bnet_VCCS_Catalog_Item {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
};

// Clears the block's three pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    return block;
}

// Allocates a cleared three-pointer block through the function at 0x1465a34b8.
Block* bnet_impl_Memory_New_bnet_impl_Vector_bnet_VCCS_Catalog_Item()
{
    void* memory = bnet_impl_Memory_s_allocator(0x18);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_impl_Vector_bnet_VCCS_Catalog_Item

// @f4 0x14268d780
namespace ns_bnet_impl_Memory_PlacementNew_21 {
namespace bnet_VCCS_AssociatedMedia_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_AssociatedMedia_ctor::Entitlement* bnet_impl_Memory_PlacementNew_21(void* ptr, const bnet_VCCS_AssociatedMedia_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_AssociatedMedia_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_21

// @f4 0x14268d7b0
namespace ns_bnet_impl_Memory_PlacementNew_22 {
namespace bnet_VCCS_Catalog_LocalizationData_FieldData_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Catalog_LocalizationData_FieldData_ctor::Entitlement* bnet_impl_Memory_PlacementNew_22(void* ptr, const bnet_VCCS_Catalog_LocalizationData_FieldData_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Catalog_LocalizationData_FieldData_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_22

// @f4 0x14268d7e0
namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_VCCS_Catalog_Item {
namespace bnet_VCCS_Catalog_Item_ctor_bnet_VCCS_Catalog_Item
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Catalog_Item_ctor_bnet_VCCS_Catalog_Item::Entitlement* bnet_impl_Memory_PlacementNew_void_bnet_VCCS_Catalog_Item(void* ptr, const bnet_VCCS_Catalog_Item_ctor_bnet_VCCS_Catalog_Item::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Catalog_Item_ctor_bnet_VCCS_Catalog_Item::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_VCCS_Catalog_Item

// @f4 0x14268d810
namespace ns_bnet_impl_Memory_PlacementNew_23 {
namespace bnet_VCCS_Fulfillment_Item_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Fulfillment_Item_ctor::Entitlement* bnet_impl_Memory_PlacementNew_23(void* ptr, const bnet_VCCS_Fulfillment_Item_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Fulfillment_Item_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_23

// @f4 0x14268d840
namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Price_bnet_VCCS_Price {
namespace bnet_VCCS_Price_ctor_bnet_VCCS_Price
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Price_ctor_bnet_VCCS_Price::Entitlement* bnet_impl_Memory_PlacementNew_bnet_VCCS_Price_bnet_VCCS_Price(void* ptr, const bnet_VCCS_Price_ctor_bnet_VCCS_Price::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Price_ctor_bnet_VCCS_Price::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Price_bnet_VCCS_Price

// @f4 0x142692a10
namespace ns_bnet_impl_Memory_Delete_65 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_31(void* apArg1);

void bnet_impl_Memory_Delete_65(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_31(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_65

// @f4 0x142692a40
namespace ns_bnet_impl_Memory_Deleter_65 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_31(void* apArg1);

void bnet_impl_Memory_Deleter_64(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_31(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_65

// @f4 0x142692c40
namespace ns_bnet_impl_Memory_New_286 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x1588-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_253()
{
    void* memory = bnet_impl_Memory_s_allocator(0x1588);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_286

// @f4 0x142692ca0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_CMS_Message_bnet_CMS_Message {
class Object_bnet_CMS_Message_ctor_bnet_CMS_Message
{
public:
    Object_bnet_CMS_Message_ctor_bnet_CMS_Message();
    char data[8];
};

Object_bnet_CMS_Message_ctor_bnet_CMS_Message* bnet_impl_Memory_PlacementNew_bnet_CMS_Message_bnet_CMS_Message(void* memory, void* unused)
{
    return new (memory) Object_bnet_CMS_Message_ctor_bnet_CMS_Message;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_CMS_Message_bnet_CMS_Message

// @f4 0x142695040
namespace ns_bnet_impl_Memory_Delete_bnet_Status_ExtServerStatusResult {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_32(void* apArg1);

void bnet_impl_Memory_Delete_bnet_Status_ExtServerStatusResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_32(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_Status_ExtServerStatusResult

// @f4 0x142695070
namespace ns_bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult {
struct TaskResource;

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(TaskResource* resource);
void bnet_impl_FixedVector_dtor_32(TaskResource* resource);

void bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult(TaskResource* resource)
{
    if (resource)
    {
        bnet_impl_FixedVector_dtor_32(resource);
        bnet_impl_detail_ToValue_ctor_helper_address(resource);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult

// @f4 0x1426950b0
namespace ns_bnet_impl_Memory_New_bnet_Status_ExtServerStatusResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x300];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x320-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_bnet_Status_ExtServerStatusResult()
{
    void* memory = bnet_impl_Memory_s_allocator(0x320);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_Status_ExtServerStatusResult

// @f4 0x1426950f0
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_Status_ExtServerStatusResult_StatusEntry {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* allocation);

struct BufferRange {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferWorkspace {
    BufferRange primary;
    std::aligned_storage<0x48, 8>::type workspaceState;
    BufferRange scratch;
};

void bnet_impl_Memory_PlacementDelete_bnet_Status_ExtServerStatusResult_StatusEntry(BufferWorkspace* workspace)
{
    if (workspace) {
        workspace->scratch.Release();
        workspace->primary.Release();
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_Status_ExtServerStatusResult_StatusEntry

// @f4 0x142695150
namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_Status_ExtServerStatusResult_StatusEntry {
namespace bnet { namespace Status { struct ExtServerStatusResult { class StatusEntry {
public:
    StatusEntry(const StatusEntry&);
}; }; } }
typedef bnet::Status::ExtServerStatusResult::StatusEntry Entry;
Entry* bnet_impl_Memory_PlacementNew_void_bnet_Status_ExtServerStatusResult_StatusEntry(Entry* dest, const Entry* src)
{
    return new (dest) Entry(*src);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_Status_ExtServerStatusResult_StatusEntry

// @f4 0x142699810
namespace ns_bnet_impl_Memory_Delete_bnet_CdpFileInfoResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_CdpFileInfoResult_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_CdpFileInfoResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpFileInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_CdpFileInfoResult

// @f4 0x142699840
namespace ns_bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_CdpFileInfoResult_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpFileInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult

// @f4 0x142699a40
namespace ns_bnet_impl_Memory_New_bnet_CdpFileInfoResult {
extern void* (*bnet_impl_Memory_s_allocator)(int);

void bnet_CdpFileInfoResult_ctor(void*);

void bnet_impl_Memory_New_bnet_CdpFileInfoResult()
{
    void* result = bnet_impl_Memory_s_allocator(992);
    if (result != 0) {
        bnet_CdpFileInfoResult_ctor(result);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_CdpFileInfoResult

// @f4 0x142699a70
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_CdpChunk {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

extern "C" void bnet_impl_Memory_PlacementDelete_bnet_CdpChunk(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x10);
    if (ptr != nullptr) {
        typedef void (*FreeFunc)(void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper);
        func(ptr);
        *reinterpret_cast<void**>(p + 0x10) = nullptr;
        *reinterpret_cast<void**>(p + 0x18) = nullptr;
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_CdpChunk

// @f4 0x142699af0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_CdpChunk_bnet_CdpChunk {
// Move-constructs a {key, id, 64-char bnet string} record in place (placement new) and returns it.
// src: reasoned names (ConstructRecord, Record, Moved); the FixedString move constructor is from the shared map.
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x50 / 8]; }; } } }
// A string type that moves through its base's move constructor.
template <class Base> struct Moved : Base {
  Moved(Moved&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_142699af0(T& v) { return static_cast<T&&>(v); }
struct Record {
  __int64 key;
  __int64 id;
  Moved<bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > > text;
  Record(Record&& other) : key(other.key), id(other.id), text(move_142699af0(other.text)) {}
};
Record* ConstructRecord(void* where, Record& value)
{
  return ::new (where) Record(move_142699af0(value));
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_CdpChunk_bnet_CdpChunk

// @f4 0x14269cb00
namespace ns_bnet_impl_Memory_Delete_bnet_CdpKeyResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_CdpKeyResult_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_CdpKeyResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpKeyResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_CdpKeyResult

// @f4 0x14269cb30
namespace ns_bnet_impl_Memory_Deleter_bnet_CdpKeyResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_CdpKeyResult_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_CdpKeyResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpKeyResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_CdpKeyResult

// @f4 0x14269cdb0
namespace ns_bnet_impl_Memory_New_bnet_CdpKeyResult {
// A list head: first and last entry, count and owner, all cleared on construction.
struct ListHead
{
    void* first;
    void* last;
    void* count;
    void* owner;

    ListHead() : first(0), last(0), count(0), owner(0) {}
};

// Scratch data kept after a list head; not initialized on construction.
struct ListScratch
{
    void* current;
    void* previous;
    void* cursor;
    void* context;
};

// Two lists with their scratch areas, 0x80 bytes.
struct ListPair
{
    ListHead primary;
    ListScratch primaryScratch;
    ListHead secondary;
    ListScratch secondaryScratch;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// Allocates and constructs a ListPair through the allocation hook; returns null when the allocation fails.
ListPair* bnet_impl_Memory_New_bnet_CdpKeyResult()
{
    return new (bnet_impl_Memory_s_allocator(sizeof(ListPair))) ListPair;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_CdpKeyResult

// @f4 0x1426a1c90
namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage {
struct Base_bnet_impl_detail_FixedString_ctor_29
{
    Base_bnet_impl_detail_FixedString_ctor_29();
    ~Base_bnet_impl_detail_FixedString_ctor_29();
    char data[0x68];
};

struct MemberBase
{
    MemberBase() : a(0), b(0), c(0) {}
    ~MemberBase();
    unsigned long long a, b, c;
};

struct Member : MemberBase
{
    Member(const Member& o) : d(0) { bnet_impl_FixedVector_operator_assign_16(o); }
    void bnet_impl_FixedVector_operator_assign_16(const Member& o);
    unsigned long long d;
};

struct Elem : Base_bnet_impl_detail_FixedString_ctor_29
{
    Elem(const Elem& src) : m68(src.m68) {}
    Member m68;
};

Elem* bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage(void* where, const Elem& src)
{
    return new (where) Elem(src);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage

// @f4 0x1426a1d00
namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaImageFile_bnet_MediaImageFile {
class Obj_bnet_MediaImageFile_ctor_2
{
public:
    Obj_bnet_MediaImageFile_ctor_2(const Obj_bnet_MediaImageFile_ctor_2& other);
    char data[8];
};

Obj_bnet_MediaImageFile_ctor_2* bnet_impl_Memory_PlacementNew_bnet_MediaImageFile_bnet_MediaImageFile(void* where, const Obj_bnet_MediaImageFile_ctor_2& src)
{
    return ::new (where) Obj_bnet_MediaImageFile_ctor_2(src);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaImageFile_bnet_MediaImageFile

// @f4 0x1426a1d30
namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaImageFile_bnet_MediaImageFile_2 {
namespace bnet_MediaImageFile_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_MediaImageFile_ctor::Entitlement* bnet_impl_Memory_PlacementNew_bnet_MediaImageFile_bnet_MediaImageFile_2(void* ptr, const bnet_MediaImageFile_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_MediaImageFile_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaImageFile_bnet_MediaImageFile_2

// @f4 0x1426a1d60
namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaLink_bnet_MediaLink {
// Move-constructs an entry in place (placement new) and returns it.
// src: reasoned names (ConstructEntry, Entry, Moved); the string move constructors are from the shared map.
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a8e00 { __int64 text; FixedString_1426a8e00(FixedString_1426a8e00&& other); ~FixedString_1426a8e00(); };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved : Base {
  Moved(Moved&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426a1d60(T& v) { return static_cast<T&&>(v); }
struct Entry {
  Moved<FixedString_1426a9130> name;
  int value;
  Moved<FixedString_1426a8e00> text;
  Entry(Entry&& other) : name(move_1426a1d60(other.name)), value(other.value), text(move_1426a1d60(other.text)) {}
};
Entry* ConstructEntry(void* where, Entry& value)
{
  return ::new (where) Entry(move_1426a1d60(value));
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_MediaLink_bnet_MediaLink

// @f4 0x1426a1dc0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Price_bnet_VCCS_Price_2 {
namespace bnet_VCCS_Price_ctor_bnet_VCCS_Price
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Price_ctor_bnet_VCCS_Price::Entitlement* bnet_impl_Memory_PlacementNew_bnet_VCCS_Price_bnet_VCCS_Price_2(void* ptr, const bnet_VCCS_Price_ctor_bnet_VCCS_Price::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Price_ctor_bnet_VCCS_Price::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Price_bnet_VCCS_Price_2

// @f4 0x1426a1df0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcAuthor_bnet_UgcAuthor {
// A bnet fixed-buffer string; its move constructor is bnet_impl_detail_FixedString_ctor_28.
struct FixedString;

FixedString* bnet_impl_detail_FixedString_ctor_28(FixedString* a_this, FixedString& a_source);

struct FixedString {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString(FixedString&& a_source) { bnet_impl_detail_FixedString_ctor_28(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString* bnet_impl_Memory_PlacementNew_bnet_UgcAuthor_bnet_UgcAuthor(void* a_memory, FixedString&& a_source)
{
    return new (a_memory) FixedString(static_cast<FixedString&&>(a_source));
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcAuthor_bnet_UgcAuthor

// @f4 0x1426a1e30
namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcComment_bnet_UgcComment {
namespace bnet_UgcComment_ctor_bnet_UgcComment
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcComment_ctor_bnet_UgcComment::Entitlement* bnet_impl_Memory_PlacementNew_bnet_UgcComment_bnet_UgcComment(void* ptr, const bnet_UgcComment_ctor_bnet_UgcComment::Entitlement& value)
{
    return ::new (ptr) bnet_UgcComment_ctor_bnet_UgcComment::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcComment_bnet_UgcComment

// @f4 0x1426a1e60
namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcContent_bnet_UgcContent {
namespace bnet_UgcContent_ctor_bnet_UgcContent
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcContent_ctor_bnet_UgcContent::Entitlement* bnet_impl_Memory_PlacementNew_bnet_UgcContent_bnet_UgcContent(void* ptr, const bnet_UgcContent_ctor_bnet_UgcContent::Entitlement& value)
{
    return ::new (ptr) bnet_UgcContent_ctor_bnet_UgcContent::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcContent_bnet_UgcContent

// @f4 0x1426a1e90
namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcNotification_bnet_UgcNotification {
namespace bnet_UgcNotification_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcNotification_ctor::Entitlement* bnet_impl_Memory_PlacementNew_bnet_UgcNotification_bnet_UgcNotification(void* ptr, const bnet_UgcNotification_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_UgcNotification_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcNotification_bnet_UgcNotification

// @f4 0x1426a1ec0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcReleaseNote_bnet_UgcReleaseNote {
namespace bnet_UgcReleaseNote_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcReleaseNote_ctor::Entitlement* bnet_impl_Memory_PlacementNew_bnet_UgcReleaseNote_bnet_UgcReleaseNote(void* ptr, const bnet_UgcReleaseNote_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_UgcReleaseNote_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_UgcReleaseNote_bnet_UgcReleaseNote

// @f4 0x1426ba6d0
namespace ns_bnet_impl_Memory_Delete_66 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_66(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_66

// @f4 0x1426ba700
namespace ns_bnet_impl_Memory_Delete_bnet_LegalDocumentContent {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_PooledBuffer_clear(void* apArg1);

void bnet_impl_Memory_Delete_bnet_LegalDocumentContent(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_PooledBuffer_clear(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_LegalDocumentContent

// @f4 0x1426ba730
namespace ns_bnet_impl_Memory_Deleter_66 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_65(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_66

// @f4 0x1426ba760
namespace ns_bnet_impl_Memory_Deleter_bnet_LegalDocumentContent {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_PooledBuffer_clear(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_LegalDocumentContent(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_PooledBuffer_clear(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_LegalDocumentContent

// @f4 0x1426ba790
namespace ns_bnet_impl_Memory_New_287 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet {

template <class T> class UniquePtr;
class FileChunk;
class HttpResponseInfo;
class LegalDocument;

// src: PDB 1.10.155
template <class Result, class Info>
class Callback
{
public:
    struct RequestSlot
    {
        RequestSlot() : token(0), id(-1) {}
        void* token;    // 0x28
        int64_t id;     // 0x30
    };

    Callback(const Callback& other)
        : m_target(other.m_target), m_ownsTarget(other.m_ownsTarget),
          m_requestChunk(0), m_requestOwner(0),
          m_responseData(0), m_responseReady(false),
          m_responseSize(0), m_responseComplete(false) {}
    virtual ~Callback();
    virtual void Invoke(Info& info);

private:
    void* m_target;                 // 0x08
    bool m_ownsTarget;              // 0x10
    void* m_requestChunk;           // 0x18
    void* m_requestOwner;           // 0x20
    RequestSlot m_slot;             // 0x28
    int32_t m_queueSlot;            // 0x38
    void* m_responseData;           // 0x40
    bool m_responseReady;           // 0x48
    char m_requestBuffer[0x200];    // 0x50
    size_t m_responseSize;          // 0x250
    bool m_responseComplete;        // 0x258
    char m_responseBuffer[0x1f8];   // 0x260
};

// src: PDB 1.10.155
template <class Bound, class Bind>
class CallbackBind : public Bound
{
public:
    CallbackBind(const CallbackBind& other)
        : Bound(other), m_boundObject(other.m_boundObject), m_boundHandler(other.m_boundHandler) {}
    virtual ~CallbackBind();

    static void* operator new(size_t bytes) throw() { return bnet_impl_Memory_s_allocator(bytes); }
    static void operator delete(void* memory) {}

private:
    void* m_boundObject;    // 0x458
    void* m_boundHandler;   // 0x460
};

namespace _impl {

class Memory
{
public:
    template <class T>
    static T* New(const T& value);
};

template <class T>
T* Memory::New(const T& value)
{
    return new T(value);
}

} // namespace _impl
} // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo>, bnet::LegalDocument> LegalDocumentCallback;

template LegalDocumentCallback* bnet::_impl::Memory::New<LegalDocumentCallback>(const LegalDocumentCallback& value);
}   // namespace ns_bnet_impl_Memory_New_287

// @f4 0x1426ba830
namespace ns_bnet_impl_Memory_New_288 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_4[];
    extern void* bnet_CallbackBind_vftable_62[];
}

struct _1426ba830_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426ba830_MovePair(_1426ba830_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426ba830_Sub1 {
    uint64_t m00;
    _1426ba830_Sub1() : m00((uint64_t)-1) {}
};

struct _1426ba830_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426ba830_Sub2() : m00(0), m08(0) {}
};

struct _1426ba830_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426ba830_MovePair mp;
    uint64_t p28;
    _1426ba830_Sub1 s1;
    uint8_t pad38[8];
    _1426ba830_Sub2 s2;
    uint8_t pad50[0x200];
    _1426ba830_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426ba830_Base(_1426ba830_Base& o)
        : vtbl(bnet_Callback_vftable_4), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426ba830_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1426ba830_CallbackWrapper : public _1426ba830_Base {
    _1426ba830_Tail tail;

    _1426ba830_CallbackWrapper(_1426ba830_CallbackWrapper& o)
        : _1426ba830_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_62;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1426ba830_CallbackWrapper* MoveClone();
};

_1426ba830_CallbackWrapper* _1426ba830_CallbackWrapper::MoveClone() {
    return new _1426ba830_CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_288

// @f4 0x1426ba8e0
namespace ns_bnet_impl_Memory_New_289 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_FileDownloader_ctor_2 {
struct Downloader {
    char storage[0x408];
    Downloader(__int64 first, __int64 second, __int64 third, __int64 fourth, __int64 fifth, __int64 sixth);
};
}

__int64 bnet_impl_Memory_New_255(__int64* firstArg, __int64* secondArg, __int64* thirdArg, __int64 fourthArg, __int64 fifthArg, __int64 sixthArg)
{
    void* memory = (void*)bnet_impl_Memory_s_allocator(0x408);
    return (__int64)new (memory) bnet_FileDownloader_ctor_2::Downloader(*firstArg, *secondArg, *thirdArg, fourthArg, fifthArg, sixthArg);
}
}   // namespace ns_bnet_impl_Memory_New_289

// @f4 0x1426ba980
namespace ns_bnet_impl_Memory_New_bnet_LegalDocumentContent {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern char bnet_LegalDocumentContent_s_fixedPool[];
struct Block {
    void* type;  // 00
    void* a;     // 08
    void* b;     // 10
    void* c;     // 18
    bool flag;   // 20
};

// Sets up the block for the type at 0x1466a4cf0.
inline Block* InitBlock(Block* block)
{
    block->type = bnet_LegalDocumentContent_s_fixedPool;
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->flag = false;
    return block;
}

// Allocates a block for the type at 0x1466a4cf0 through the function at 0x1465a34b8.
Block* bnet_impl_Memory_New_bnet_LegalDocumentContent()
{
    void* memory = bnet_impl_Memory_s_allocator(0x28);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_LegalDocumentContent

// @f4 0x1426bcf50
namespace ns_bnet_impl_Memory_Delete_67 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_67(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_67

// @f4 0x1426bcf80
namespace ns_bnet_impl_Memory_Delete_68 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_68(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_68

// @f4 0x1426bcfb0
namespace ns_bnet_impl_Memory_Delete_69 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_69(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_69

// @f4 0x1426bcfe0
namespace ns_bnet_impl_Memory_Delete_70 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_70(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_70

// @f4 0x1426bd010
namespace ns_bnet_impl_Memory_Delete_71 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_71(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_71

// @f4 0x1426bd040
namespace ns_bnet_impl_Memory_Delete_72 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_72(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_72

// @f4 0x1426bd070
namespace ns_bnet_impl_Memory_Delete_bnet_AccountResult {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

struct ReleaseSlot
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object
{
    ReleaseSlot first;
    ReleaseSlot second;
};

void bnet_impl_Memory_Delete_bnet_AccountResult(Object* p)
{
    if (p)
    {
        p->~Object();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_AccountResult

// @f4 0x1426bd0d0
namespace ns_bnet_impl_Memory_Delete_bnet_ListRequiredLegalDocumentsRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_ListRequiredLegalDocumentsRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_ListRequiredLegalDocumentsRequest

// @f4 0x1426bd100
namespace ns_bnet_impl_Memory_Deleter_67 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_66(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_67

// @f4 0x1426bd130
namespace ns_bnet_impl_Memory_Deleter_68 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_67(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_68

// @f4 0x1426bd160
namespace ns_bnet_impl_Memory_Deleter_69 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_68(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_69

// @f4 0x1426bd190
namespace ns_bnet_impl_Memory_Deleter_70 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_69(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_70

// @f4 0x1426bd1c0
namespace ns_bnet_impl_Memory_Deleter_71 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_70(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_71

// @f4 0x1426bd1f0
namespace ns_bnet_impl_Memory_Deleter_72 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_71(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_72

// @f4 0x1426bd220
namespace ns_bnet_impl_Memory_Deleter_bnet_AccountResult {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

struct ReleaseSlot
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object
{
    ReleaseSlot first;
    ReleaseSlot second;
};

void bnet_impl_Memory_Deleter_bnet_AccountResult(Object* p)
{
    if (p)
    {
        p->~Object();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_AccountResult

// @f4 0x1426bd280
namespace ns_bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest

// @f4 0x1426bd400
namespace ns_bnet_impl_Memory_New_290 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    volatile unsigned char m38; // +0x38
    uint8_t pad39[0x27];
    void* m60; // +0x60
    __int64 m68; // +0x68
    int8_t pad70[0x8];
    void* m78; // +0x78
    unsigned char m80; // +0x80
    bool pad81[0x207];
    void* m288; // +0x288
    unsigned char m290; // +0x290
    uint8_t pad291[0x1ff];
    void* m490; // +0x490
    void* m498; // +0x498
    void* m4a0; // +0x4a0
    ~Object() throw() {}
    Object& operator=(const Object& rhs_) { m0 = rhs_.m0; m8 = rhs_.m8; m10 = rhs_.m10; m18 = rhs_.m18; m20 = rhs_.m20; m28 = rhs_.m28; m30 = rhs_.m30; m38 = rhs_.m38; m60 = rhs_.m60; m68 = rhs_.m68; m78 = rhs_.m78; m80 = rhs_.m80; m288 = rhs_.m288; m290 = rhs_.m290; m490 = rhs_.m490; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad11, rhs_.pad11, sizeof(pad11)); memcpy(pad39, rhs_.pad39, sizeof(pad39)); memcpy(pad70, rhs_.pad70, sizeof(pad70)); memcpy(pad81, rhs_.pad81, sizeof(pad81)); memcpy(pad291, rhs_.pad291, sizeof(pad291)); return *this; }
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x47f];
    void* m490; // +0x490
    void* m498; // +0x498
    void* m4a0; // +0x4a0
    Object* bnet_impl_Memory_New_256();
    Object2(const Object2& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m490 = (&rhs_.m490)[0]; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad11, rhs_.pad11, sizeof(pad11)); }
    Object2() {}
    __forceinline Object2& operator=(const Object2& rhs_) { m8 = (&rhs_.m8)[0]; m10 = rhs_.m10; m490 = rhs_.m490; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad11, rhs_.pad11, sizeof(pad11)); return *this; }
};

extern unsigned char bnet_Callback_vftable_24[];
extern unsigned char bnet_CallbackBind_vftable_65[];
extern Object* (*bnet_impl_Memory_s_allocator)(int);

Object* Object2::bnet_impl_Memory_New_256()
{

    Object* ret_p2;
    {
      Object* result = (Object*)bnet_impl_Memory_s_allocator(0x4a8);
      if (0 != result)
      {
          result->m0 = bnet_Callback_vftable_24;
          result->m8 = this->m8;
          result->m10 = this->m10;
          (&result->m18)[0] = 0;
          result->m20 = 0;
          (&result->m28)[0] = 0;
          result->m30 = 0;
          result->m38 = 0;
          (&result->m20)[0] = (&result->m18)[0];
          result->m60 = 0;
          result->m68 = -1;
          result->m78 = 0;
          result->m80 = 0;
          result->m288 = 0;
          result->m290 = 0;
          result->m0 = bnet_CallbackBind_vftable_65;
          result->m490 = this->m490;
          result->m498 = this->m498;
          result->m4a0 = (&this->m4a0)[0];
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = 0;
    }
    exit_p2:
    return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_New_290

// @f4 0x1426bd4c0
namespace ns_bnet_impl_Memory_New_291 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);

struct BaseCb;
void bnet_Callback_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0x488];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
}
class HttpResponseInfo;
class AuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> BindT;

BindT* New(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BindT));
    return new (mem) BindT(src);
}
}   // namespace ns_bnet_impl_Memory_New_291

// @f4 0x1426bd550
namespace ns_bnet_impl_Memory_New_292 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_11[];
    extern void* bnet_CallbackBind_vftable_64[];
}

struct _1426bd550_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426bd550_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426bd550_Sub1 {
    uint64_t m00;
    _1426bd550_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd550_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd550_Sub2() : m00(0), m08(0) {}
};

struct _1426bd550_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd550_Zero3 z;
    _1426bd550_Sub1 s1;
    uint8_t pad38[8];
    _1426bd550_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd550_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426bd550_Base(const _1426bd550_Base& o)
        : vtbl(bnet_Callback_vftable_11), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426bd550_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd550_CallbackBind : public _1426bd550_Base {
    _1426bd550_Tail tail;

    _1426bd550_CallbackBind(const _1426bd550_CallbackBind& o)
        : _1426bd550_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_64;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd550_CallbackBind* Clone();
};

_1426bd550_CallbackBind* _1426bd550_CallbackBind::Clone() {
    return new _1426bd550_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_292

// @f4 0x1426bd600
namespace ns_bnet_impl_Memory_New_293 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_11[];
    extern void* bnet_CallbackBind_vftable_64[];
}

struct _1426bd600_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426bd600_MovePair(_1426bd600_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426bd600_Sub1 {
    uint64_t m00;
    _1426bd600_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd600_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd600_Sub2() : m00(0), m08(0) {}
};

struct _1426bd600_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd600_MovePair mp;
    uint64_t p28;
    _1426bd600_Sub1 s1;
    uint8_t pad38[8];
    _1426bd600_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd600_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426bd600_Base(_1426bd600_Base& o)
        : vtbl(bnet_Callback_vftable_11), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426bd600_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd600_CallbackBind : public _1426bd600_Base {
    _1426bd600_Tail tail;

    _1426bd600_CallbackBind(_1426bd600_CallbackBind& o)
        : _1426bd600_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_64;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd600_CallbackBind* MoveClone();
};

_1426bd600_CallbackBind* _1426bd600_CallbackBind::MoveClone() {
    return new _1426bd600_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_293

// @f4 0x1426bd6c0
namespace ns_bnet_impl_Memory_New_294 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_25[];
    extern void* bnet_CallbackBind_vftable_63[];
}

struct _1426bd6c0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426bd6c0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426bd6c0_Sub1 {
    uint64_t m00;
    _1426bd6c0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd6c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd6c0_Sub2() : m00(0), m08(0) {}
};

struct _1426bd6c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd6c0_Zero3 z;
    _1426bd6c0_Sub1 s1;
    uint8_t pad38[8];
    _1426bd6c0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd6c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426bd6c0_Base(const _1426bd6c0_Base& o)
        : vtbl(bnet_Callback_vftable_25), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426bd6c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd6c0_CallbackBind : public _1426bd6c0_Base {
    _1426bd6c0_Tail tail;

    _1426bd6c0_CallbackBind(const _1426bd6c0_CallbackBind& o)
        : _1426bd6c0_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_63;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd6c0_CallbackBind* Clone();
};

_1426bd6c0_CallbackBind* _1426bd6c0_CallbackBind::Clone() {
    return new _1426bd6c0_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_294

// @f4 0x1426bd770
namespace ns_bnet_impl_Memory_New_295 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_25[];
    extern void* bnet_CallbackBind_vftable_63[];
}

struct _1426bd770_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426bd770_MovePair(_1426bd770_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426bd770_Sub1 {
    uint64_t m00;
    _1426bd770_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd770_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd770_Sub2() : m00(0), m08(0) {}
};

struct _1426bd770_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd770_MovePair mp;
    uint64_t p28;
    _1426bd770_Sub1 s1;
    uint8_t pad38[8];
    _1426bd770_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd770_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    _1426bd770_Base(_1426bd770_Base& o)
        : vtbl(bnet_Callback_vftable_25), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426bd770_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd770_CallbackBind : public _1426bd770_Base {
    _1426bd770_Tail tail;

    _1426bd770_CallbackBind(_1426bd770_CallbackBind& o)
        : _1426bd770_Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_63;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd770_CallbackBind* MoveClone();
};

_1426bd770_CallbackBind* _1426bd770_CallbackBind::MoveClone() {
    return new _1426bd770_CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_295

// @f4 0x1426bd830
namespace ns_bnet_impl_Memory_New_296 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_15[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_15;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper* CreateHttpResponseWrapper_bfa368bf(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_296

// @f4 0x1426bd8a0
namespace ns_bnet_impl_Memory_New_297 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_15[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_15; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_261() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_261() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_297

// @f4 0x1426bd920
namespace ns_bnet_impl_Memory_New_bnet_AccountResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
};

// Clears the block's four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a cleared four-pointer block through the function at 0x1465a34b8.
Block* bnet_impl_Memory_New_bnet_AccountResult()
{
    void* memory = bnet_impl_Memory_s_allocator(0x20);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_AccountResult

// @f4 0x1426bd960
namespace ns_bnet_impl_Memory_New_298 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned int);
struct _bnet_CdpAuthenticationRequest_ctor
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _bnet_CdpAuthenticationRequest_ctor(void*, void*, unsigned int, void*);
};
_bnet_CdpAuthenticationRequest_ctor* bnet_impl_Memory_New_262(void* a1, void** a2, unsigned int* a3, void* a4)
{
    return new (bnet_impl_Memory_s_allocator(0x22668u)) _bnet_CdpAuthenticationRequest_ctor(a1, *a2, *a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_298

// @f4 0x1426bd9e0
namespace ns_bnet_impl_Memory_New_299 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_ListRequiredLegalDocumentsRequest_ctor_4 { public: _bnet_ListRequiredLegalDocumentsRequest_ctor_4(void*,void*,int,int,void*); };
_bnet_ListRequiredLegalDocumentsRequest_ctor_4* bnet_impl_Memory_New_263(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_ListRequiredLegalDocumentsRequest_ctor_4(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_299

// @f4 0x1426bda70
namespace ns_bnet_impl_Memory_New_300 {
namespace bnet { class SessionResumeTokenRequest {
public:
    SessionResumeTokenRequest(void *, void *, void *);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and SessionResumeTokenRequest constructor
bnet::SessionResumeTokenRequest* CreateSessionResumeTokenRequest(void * first, void * second, void * third) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::SessionResumeTokenRequest(first, second, third);
}
}   // namespace ns_bnet_impl_Memory_New_300

// @f4 0x1426c3c30
namespace ns_bnet_impl_Memory_Delete_bnet_UpgradeTokenResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void bnet_impl_Memory_Delete_bnet_UpgradeTokenResult(bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UpgradeTokenResult

// @f4 0x1426c3c70
namespace ns_bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult(bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult

// @f4 0x1426c3cb0
namespace ns_bnet_impl_Memory_New_bnet_UpgradeTokenResult_bnet_AccessToken_bool {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct FixedString {
 char* data; char* end; char* capacity; unsigned __int64 length; char local[0x450];
 FixedString(FixedString&&);
 ~FixedString();
};
struct StringValue {
 FixedString text; unsigned int type;
 StringValue(StringValue&& other):text(static_cast<FixedString&&>(other.text)),type(other.type){}
};
struct StringOption:public StringValue {
 bool enabled;
 StringOption(StringValue&& other,const bool& option):StringValue(static_cast<StringValue&&>(other)),enabled(option){}
};
StringOption* bnet_impl_Memory_New_bnet_UpgradeTokenResult_bnet_AccessToken_bool(StringValue&& value,const bool& enabled) {
 return new(bnet_impl_Memory_s_allocator(0x480)) StringOption(static_cast<StringValue&&>(value),enabled);
}
}   // namespace ns_bnet_impl_Memory_New_bnet_UpgradeTokenResult_bnet_AccessToken_bool

// @f4 0x1426c4d30
namespace ns_bnet_impl_Memory_New_bnet_TwitchAccountInfoResult {
typedef uint64_t code_t(...);


extern code_t *bnet_impl_Memory_s_allocator;

static __forceinline void Help_1(uint64_t * pu1)
{
    pu1[2] = 0;
    pu1[3] = 0;
}

static __forceinline void Help_2(uint64_t * pu1)
{
    *(uint8_t *)(pu1 + 0xd) = 0;
    pu1[10] = pu1[9];
}

static __forceinline void Help_3(uint64_t *& pu1)
{
    pu1[0x16] = 0;
    *(0x17 + pu1) = 0;
}

uint64_t * bnet_impl_Memory_New_bnet_TwitchAccountInfoResult(void)
{

  uint64_t *pu1;

  pu1 = (uint64_t *)(*bnet_impl_Memory_s_allocator)(0x130);
  uint64_t * ret_p2;
  if (pu1 != (uint64_t *)0x0) {
    *pu1 = 0;
    pu1[1] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        pu1_in1[2] = 0;
        pu1_in1[3u] = 0;
    }
    *(bool *)(pu1 + 4) = 0;
    pu1[1] = *pu1;
    pu1[9] = 0;
    *(10 + pu1) = 0;
    pu1[0xb] = 0;
    pu1[0xc] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        *(uint8_t *)(pu1_in1 + 0xd) = 0;
        pu1_in1[10] = pu1_in1[9];
    }
    *(pu1 + 0x15) = 0;
    {
        uint64_t *& pu1_in1 = pu1;
        pu1_in1[0x16] = 0;
        *(0x17 + pu1_in1) = 0;
    }
    pu1[0x18] = 0;
    *(uint8_t *)(0x19 + pu1) = 0;
    pu1[0x16] = pu1[0x15];
    { ret_p2 = pu1; goto exit_p2; }
  }
  ret_p2 = (uint64_t *)0x0;
  exit_p2:
  return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_TwitchAccountInfoResult

// @f4 0x1426c5f30
namespace ns_bnet_impl_Memory_Delete_bnet_BeamUserData {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_BeamUserData_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_BeamUserData(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_BeamUserData_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_BeamUserData

// @f4 0x1426c5f60
namespace ns_bnet_impl_Memory_Deleter_bnet_BeamUserData {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_BeamUserData_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_BeamUserData(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_BeamUserData_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_BeamUserData

// @f4 0x1426c5f90
namespace ns_bnet_impl_Memory_New_bnet_BeamUserData {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x44f];
    unsigned int m470; // +0x470
    uint8_t pad474[0x4];
    void* __restrict m478; // +0x478
    void* m480; // +0x480
    void* m488; // +0x488
    void* m490; // +0x490
    unsigned char m498; // +0x498
    uint8_t pad499[0x27];
    void* m4c0; // +0x4c0
    void* m4c8; // +0x4c8
    void* m4d0; // +0x4d0
    void* m4d8; // +0x4d8
    unsigned char m4e0; // +0x4e0
};

extern Object* (*bnet_impl_Memory_s_allocator)(int);

static inline void Help_1(Object*& ret_p2, Object*& result)
{
    ret_p2 = result;
}

Object* bnet_impl_Memory_New_bnet_BeamUserData()
{
    Object* ret_p2;
    Object* result = (Object*)bnet_impl_Memory_s_allocator(0x520);
    if (result != 0)
    {
        result->m0 = 0;
        (&result->m8)[0] = 0;
        result->m10 = 0;
        (&result->m18)[0] = 0;
        (&result->m20)[0] = 0;
        result->m8 = result->m0;
        result->m470 = 6;
        result->m478 = 0;
        result->m480 = 0;
        (&result->m488)[0] = 0;
        result->m490 = 0;
        result->m498 = 0;
        (&result->m480)[0] = result->m478;
        result->m4c0 = 0;
        (&result->m4c8)[0] = 0;
        result->m4d0 = 0;
        result->m4d8 = 0;
        result->m4e0 = 0;
        (&result->m4c8)[0] = result->m4c0;
        { {
            Object*& ret_p2_in1 = ret_p2;
            Object*& result_in1 = result;
            ret_p2_in1 = result_in1;
        } goto exit_p2; }
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_BeamUserData

// @f4 0x1426c68d0
namespace ns_bnet_impl_Memory_Delete_bnet_ExternalAccountInfo {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_ExternalAccountInfo_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_ExternalAccountInfo(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_ExternalAccountInfo_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_ExternalAccountInfo

// @f4 0x1426c6900
namespace ns_bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_ExternalAccountInfo_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_ExternalAccountInfo_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo

// @f4 0x1426c6930
namespace ns_bnet_impl_Memory_New_bnet_ExternalAccountInfo {
extern void* (*bnet_impl_Memory_s_allocator)(int);

void bnet_ExternalAccountInfo_ctor(void*);

void bnet_impl_Memory_New_bnet_ExternalAccountInfo()
{
    void* result = bnet_impl_Memory_s_allocator(264);
    if (result != 0) {
        bnet_ExternalAccountInfo_ctor(result);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_ExternalAccountInfo

// @f4 0x1426ce540
namespace ns_bnet_impl_Memory_Delete_73 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_43(void* apArg1);

void bnet_impl_Memory_Delete_73(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_43(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_73

// @f4 0x1426ce570
namespace ns_bnet_impl_Memory_Deleter_73 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_43(void* apArg1);

void bnet_impl_Memory_Deleter_72(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_43(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_73

// @f4 0x1426ce5a0
namespace ns_bnet_impl_Memory_New_301 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x730];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x750-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_264()
{
    void* memory = bnet_impl_Memory_s_allocator(0x750);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_301

// @f4 0x1426ce5f0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_Entitlements_Mapping {
void bnet_EntitlementsType_BaseMapping_ctor_void(void*);

void* bnet_impl_Memory_PlacementNew_bnet_Entitlements_Mapping(void* object)
{
    if (object != 0) {
        bnet_EntitlementsType_BaseMapping_ctor_void(object);
        return object;
    }
    return 0;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_Entitlements_Mapping

// @f4 0x1426ce620
namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_Entitlements_Mapping {
struct Obj;
void bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(Obj* self, const Obj* src);

struct Obj
{
    char unk000[0x728];
    void* unk728;
    Obj(const Obj& o)
    {
        bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(this, &o);
        unk728 = o.unk728;
    }
};

Obj* bnet_impl_Memory_PlacementNew_void_bnet_Entitlements_Mapping(Obj* dest, const Obj* src)
{
    return new (dest) Obj(*src);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_Entitlements_Mapping

// @f4 0x1426d0f20
namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia {
// reasoned: a position inside the string buffer
struct Iterator
{
	Iterator() : m_pos(0)
	{
	}

	char* m_pos;
};

// reasoned: a string with an inline buffer of N characters (begin/end/capacity over m_local)
template <unsigned N> class FixedString
{
public:
	FixedString() : m_capacity(0), m_allocated(0)
	{
		m_local[0] = 0;
		m_end = m_begin;
	}

	Iterator m_begin;   // 00
	Iterator m_end;     // 08
	char* m_capacity;    // 10
	char* m_allocated;   // 18
	char m_local[N];     // 20
};

// reasoned: an error code followed by two inline strings
struct ErrorStrings
{
	ErrorStrings() : m_error(0)
	{
	}

	int m_error;                             // 000
	FixedString<200> m_first;      // 008
	FixedString<200> m_second;     // 0f0
};

// reasoned: placement construct helper; no name or signature is known
ErrorStrings* bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia(ErrorStrings* apObject)
{
	return new (apObject) ErrorStrings();
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia

// @f4 0x1426d0f80
namespace ns_bnet_impl_Memory_PlacementNew_24 {
struct _bnet_VCCS_AssociatedMedia_ctor { int unk00; _bnet_VCCS_AssociatedMedia_ctor(const _bnet_VCCS_AssociatedMedia_ctor& src); };

_bnet_VCCS_AssociatedMedia_ctor* bnet_impl_Memory_PlacementNew_24(_bnet_VCCS_AssociatedMedia_ctor* dest, const _bnet_VCCS_AssociatedMedia_ctor* src)
{ return new (dest) _bnet_VCCS_AssociatedMedia_ctor(*src); }
}   // namespace ns_bnet_impl_Memory_PlacementNew_24

// @f4 0x1426d0fb0
namespace ns_bnet_impl_Memory_PlacementNew_25 {
// bnet_impl_Memory_PlacementNew_25: copy-constructs one element of the block's element type into
// storage the caller provides, and hands the storage back.
// The element type's copy constructor is out of line at 0x14268ed30, so the
// stand-in class carries that address; only its copy constructor matters here.
struct _bnet_VCCS_Catalog_LocalizationData_FieldData_ctor
{
    int unk00;

    _bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(const _bnet_VCCS_Catalog_LocalizationData_FieldData_ctor& src);
};

_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor* bnet_impl_Memory_PlacementNew_25(_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor* dest, const _bnet_VCCS_Catalog_LocalizationData_FieldData_ctor* src)
{
    return new (dest) _bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(*src);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_25

// @f4 0x1426d1020
namespace ns_bnet_impl_Memory_PlacementNew_26 {
namespace bnet_VCCS_Fulfillment_Item_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Fulfillment_Item_ctor::Entitlement* bnet_impl_Memory_PlacementNew_26(void* ptr, const bnet_VCCS_Fulfillment_Item_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Fulfillment_Item_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_26

// @f4 0x1426d1050
namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Price {
struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    uint8_t m18;
    uint8_t pad19[0x7];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    uint8_t m40;
    uint8_t pad41[0xc7];
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    void* m128;
    void* m130;
    uint8_t pad138[0x5d0];
    uint8_t m708;
};

Object* bnet_impl_Memory_PlacementNew_bnet_VCCS_Price(Object* apArg1)
{
    Object* result = apArg1;
    if (apArg1 != nullptr)
    {
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        (&apArg1->m18)[0] = 0;
        apArg1->m20 = 0;
        (&apArg1->m28)[0] = 0;
        apArg1->m30 = 0;
        apArg1->m38 = 0;
        (&apArg1->m40)[0] = 0;
        (&result->m28)[0] = apArg1->m20;
        result->m108 = 0;
        result->m110 = 0;
        result->m118 = 0;
        result->m120 = 0;
        result->m128 = 0;
        result->m130 = 0;
        (&result->m708)[0] = 0;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Price

// @f4 0x1426dad40
namespace ns_bnet_impl_Memory_PlacementNew_bnet_LegalDocument_bnet_LegalDocument {
namespace bnet_LegalDocument_ctor_bnet_LegalDocument
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_LegalDocument_ctor_bnet_LegalDocument::Entitlement* bnet_impl_Memory_PlacementNew_bnet_LegalDocument_bnet_LegalDocument(void* ptr, const bnet_LegalDocument_ctor_bnet_LegalDocument::Entitlement& value)
{
    return ::new (ptr) bnet_LegalDocument_ctor_bnet_LegalDocument::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_LegalDocument_bnet_LegalDocument

// @f4 0x1426dbe30
namespace ns_bnet_impl_Memory_Delete_bnet_CdpAuthenticationResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void bnet_impl_Memory_Delete_bnet_CdpAuthenticationResult(bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_CdpAuthenticationResult

// @f4 0x1426dbe70
namespace ns_bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult(bnet_impl_Memory_Delete_bnet_UpgradeTokenResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult

// @f4 0x1426dbeb0
namespace ns_bnet_impl_Memory_New_bnet_CdpAuthenticationResult_bnet_CdpAccessToken {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct FixedString { FixedString(FixedString&&); };
struct StringOwner { FixedString value; StringOwner(StringOwner&& other):value(static_cast<FixedString&&>(other.value)){} };
StringOwner* bnet_impl_Memory_New_bnet_CdpAuthenticationResult_bnet_CdpAccessToken(StringOwner&& parameter) { return new(bnet_impl_Memory_s_allocator(0x728)) StringOwner(static_cast<StringOwner&&>(parameter)); }
}   // namespace ns_bnet_impl_Memory_New_bnet_CdpAuthenticationResult_bnet_CdpAccessToken

// @f4 0x1426dccd0
namespace ns_bnet_impl_Memory_Delete_bnet_User {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_User_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_User(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_User_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_User

// @f4 0x1426dcd00
namespace ns_bnet_impl_Memory_Deleter_bnet_User {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_User_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_User(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_User_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_User

// @f4 0x1426dcd30
namespace ns_bnet_impl_Memory_New_bnet_User {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_User_ctor { public: _bnet_User_ctor(); };
_bnet_User_ctor* bnet_impl_Memory_New_bnet_User() { return new(bnet_impl_Memory_s_allocator(0x10)) _bnet_User_ctor; }
}   // namespace ns_bnet_impl_Memory_New_bnet_User

// @f4 0x1426e1880
namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Fulfillment_Entitlement {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* __restrict m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x3f];
    void* volatile m68; // +0x68
    void* volatile m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    volatile uint8_t m88; // +0x88
    uint8_t pad89[0x57];
    void* me0; // +0xe0
    volatile unsigned char me8; // +0xe8
    bool pade9[0xff];
    void* volatile m1e8; // +0x1e8
    void* volatile m1f0; // +0x1f0
    void* m1f8; // +0x1f8
    void* volatile m200; // +0x200
    unsigned char m208; // +0x208
    __forceinline Object& operator=(const Object& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m18 = (&rhs_.m18)[0]; m20 = rhs_.m20; m28 = rhs_.m28; m68 = rhs_.m68; m70 = rhs_.m70; m78 = rhs_.m78; m80 = rhs_.m80; m88 = rhs_.m88; me0 = rhs_.me0; me8 = rhs_.me8; m1e8 = rhs_.m1e8; m1f0 = rhs_.m1f0; m1f8 = rhs_.m1f8; m200 = rhs_.m200; m208 = rhs_.m208; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); memcpy(pad89, rhs_.pad89, sizeof(pad89)); memcpy(pade9, (&rhs_.pade9)[0], sizeof(pade9)); return *this; }
    __forceinline Object(const Object& rhs_) : m8(rhs_.m8), m10(rhs_.m10), m18(rhs_.m18), m20(rhs_.m20), m28(rhs_.m28), m70(rhs_.m70), m78(rhs_.m78), m80(rhs_.m80), m88(rhs_.m88), me0(rhs_.me0), me8(rhs_.me8), m1f8(rhs_.m1f8), m208(rhs_.m208) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); memcpy(pad89, (&rhs_.pad89)[0], sizeof(pad89)); memcpy(pade9, rhs_.pade9, sizeof(pade9)); }
    Object() {}
};


static __forceinline void Help_1(Object*& apArg1)
{
    apArg1->m10 = apArg1->m8;
    (&apArg1->m70)[0] = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
}

static __forceinline void Help_2(Object* apArg1)
{
    apArg1->m1f8 = 0;
    (&apArg1->m200)[0] = 0;
    apArg1->m208 = 0;
}

static inline void Help_3(Object*& apArg1)
{
    apArg1->m10 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m68 = 0;
}

void* bnet_impl_Memory_PlacementNew_bnet_VCCS_Fulfillment_Entitlement(Object* apArg1)
{
    void* ret_p2;
    if (apArg1)
    {
        apArg1->m8 = 0;
        apArg1->m18 = 0;
        Help_3(apArg1);
        Help_1(apArg1);
        apArg1->m88 = 0;
        apArg1->m70 = apArg1->m68;
        (&apArg1->me0)[0] = 0;
        apArg1->me8 = 0;
        apArg1->m1e8 = 0;
        (&apArg1->m1f0)[0] = 0;
        Help_2(apArg1);
        apArg1->m1f0 = (&apArg1->m1e8)[0];
        ret_p2 = apArg1; goto exit_p2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Fulfillment_Entitlement

// @f4 0x1426e1920
namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Currency_Info {
struct Object;

struct Object
{
    void* volatile m0; // +0x0
    void* volatile m8; // +0x8
    void* volatile m10; // +0x10
    void* volatile m18; // +0x18
    volatile unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* volatile m30; // +0x30
    void* volatile m38; // +0x38
    void* volatile m40; // +0x40
    void* volatile m48; // +0x48
    volatile unsigned char m50; // +0x50
    uint8_t pad51[0x17];
    void* volatile m68; // +0x68
    void* volatile m70; // +0x70
    void* volatile m78; // +0x78
    void* volatile m80; // +0x80
    volatile unsigned char m88; // +0x88
};


void* bnet_impl_Memory_PlacementNew_bnet_VCCS_Currency_Info(Object* apArg1)
{
    void* ret_p2;
    if (apArg1 != 0)
    {
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
        (&apArg1->m20)[0] = 0;
        apArg1->m8 = apArg1->m0;
        apArg1->m30 = 0;
        apArg1->m38 = 0;
        apArg1->m40 = 0;
        apArg1->m48 = 0;
        apArg1->m50 = 0;
        apArg1->m38 = apArg1->m30;
        apArg1->m68 = 0;
        (&apArg1->m70)[0] = 0;
        apArg1->m78 = 0;
        apArg1->m80 = 0;
        apArg1->m88 = 0;
        apArg1->m70 = apArg1->m68;
        { ret_p2 = apArg1; goto exit_p2; }
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_VCCS_Currency_Info

// @f4 0x1426e1990
namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_VCCS_Fulfillment_DetailsType {
// A 32-bit value.
struct Value
{
	unsigned int m_value;  // 00

	Value(const Value& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value* bnet_impl_Memory_PlacementNew_void_bnet_VCCS_Fulfillment_DetailsType(void* a_where, const Value& a_value)
{
	return new (a_where) Value(a_value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_void_bnet_VCCS_Fulfillment_DetailsType

// @f4 0x1426e19a0
namespace ns_bnet_impl_Memory_PlacementNew_unsigned_int64_unsigned_int64 {
void** bnet_impl_Memory_PlacementNew_unsigned_int64_unsigned_int64(void** target, void* const* source)
{
    void** result = target;
    if (result)
        *result = *source;
    else
        result = 0;
    return result;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_unsigned_int64_unsigned_int64

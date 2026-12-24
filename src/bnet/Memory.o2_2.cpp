// Functions of bnet/Memory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>
#include <utility>
#include <vector>

// @f4 0x142608680
namespace ns_bnet_impl_Memory_Delete_9 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_9

// @f4 0x1426086b0
namespace ns_bnet_impl_Memory_Delete_10 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_10

// @f4 0x1426086e0
namespace ns_bnet_impl_Memory_Delete_11 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_11(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_11

// @f4 0x142608710
namespace ns_bnet_impl_Memory_Deleter_9 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_9

// @f4 0x142608740
namespace ns_bnet_impl_Memory_Deleter_10 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_10

// @f4 0x142608770
namespace ns_bnet_impl_Memory_Deleter_11 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_11(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_11

// @f4 0x142608c20
namespace ns_bnet_impl_Memory_New_121 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_11[];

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
struct HttpResponseCallbackWrapper_761a9567 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_761a9567(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_11;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_761a9567* CreateHttpResponseWrapper_761a9567(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_761a9567(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_121

// @f4 0x142608c90
namespace ns_bnet_impl_Memory_New_122 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_11[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_11; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_107() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_107() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_122

// @f4 0x142608d10
namespace ns_bnet_impl_Memory_New_123 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable;
extern const void* bnet_CallbackWrapper_vftable_10;

// src: reasoned names for the callback allocation and its captured response state.
namespace bnet
{
    struct CallbackStringAllocator
    {
    };

    struct CallbackResponseString
    {
        CallbackStringAllocator allocator;
        size_t length;
        char text[512];

        void Clear()
        {
            length = 0;
            text[length] = '\0';
        }
    };

    struct CallbackResponseState
    {
        void* response;
        int64_t status;
        CallbackResponseString headers;
        CallbackResponseString body;
        void* context;

        void Reset()
        {
            memset(&response, 0, sizeof(response));
            status = -1;
            headers.Clear();
            body.Clear();
        }
    };

    // src: RTTI for the response callback and its wrapper.
    struct HttpResponseCallback
    {
        const void* vtable;
        void* target;
        bool ownsTarget;

        HttpResponseCallback(const HttpResponseCallback& callback)
            : vtable(&bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), target(callback.target), ownsTarget(callback.ownsTarget)
        {
        }
    };

    struct HttpResponseCallbackWrapper : HttpResponseCallback
    {
        CallbackResponseState responseState;

        static void* operator new(size_t size) throw()
        {
            return bnet_impl_Memory_s_allocator(size);
        }

        explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
            : HttpResponseCallback(callback)
        {
            responseState.Reset();
            vtable = &bnet_CallbackWrapper_vftable_10;
        }
    };
}

// src: reasoned name for an allocating callback copy.
bnet::HttpResponseCallback* bnet_impl_Memory_New_108(const bnet::HttpResponseCallback* callback)
{
    return new bnet::HttpResponseCallbackWrapper(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_123

// @f4 0x142608d80
namespace ns_bnet_impl_Memory_New_124 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_10[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_10; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_109() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_109() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_124

// @f4 0x142608e00
namespace ns_bnet_impl_Memory_New_125 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_12[];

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
struct HttpResponseCallbackWrapper_cb01a838 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_cb01a838(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_12;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_cb01a838* CreateHttpResponseWrapper_cb01a838(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_cb01a838(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_125

// @f4 0x142608e70
namespace ns_bnet_impl_Memory_New_126 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_12[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_12; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_110() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_110() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_126

// @f4 0x142608ef0
namespace ns_bnet_impl_Memory_New_127 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_EventLog_CollectErrorRequest_ctor { public: _bnet_EventLog_CollectErrorRequest_ctor(void*,void*,void*,void*,void*); };
_bnet_EventLog_CollectErrorRequest_ctor* bnet_impl_Memory_New_111(void* first,void* const& second,void* const& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x23628)) _bnet_EventLog_CollectErrorRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_127

// @f4 0x142608f80
namespace ns_bnet_impl_Memory_New_128 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
namespace bnet_EventLog_CollectLogBatchRequest_ctor {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, void* a3, unsigned int a4, bnet_EventLog_CollectLogBatchRequest_ctor::Stack16* s, void* a6); };
}
// bnet_impl_Memory_New_112: allocate a 0x23628-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* bnet_impl_Memory_New_112(void* a1, void** a2, void** a3, unsigned int* a4, void const* a5, void* a6)
{
    bnet_EventLog_CollectLogBatchRequest_ctor::Stack16 s;
    return new (bnet_impl_Memory_s_allocator(0x23628)) bnet_EventLog_CollectLogBatchRequest_ctor::Obj(
        a1, *a2, *a3, *a4, (memcpy(&s, a5, 16), &s), a6);
}
}   // namespace ns_bnet_impl_Memory_New_128

// @f4 0x142611020
namespace ns_bnet_impl_Memory_New_132 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_VCCS_Wallet_PurchaseRequest_ctor_2 { public: _bnet_VCCS_Wallet_PurchaseRequest_ctor_2(void*,void*,unsigned int,void*,void*); };
_bnet_VCCS_Wallet_PurchaseRequest_ctor_2* bnet_impl_Memory_New_116(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Wallet_PurchaseRequest_ctor_2(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_132

// @f4 0x1426110b0
namespace ns_bnet_impl_Memory_New_133 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace bnet_VCCS_Wallet_PurchaseRequest_ctor {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// bnet_impl_Memory_New_117: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1425e1dd0 (identical allocation/EH frame); here
// the third parameter points to an int read into the constructor's 4th arg.
void* bnet_impl_Memory_New_117(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (bnet_impl_Memory_s_allocator(0x22668)) bnet_VCCS_Wallet_PurchaseRequest_ctor::Obj(a1, a2, *a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_133

// @f4 0x142611130
namespace ns_bnet_impl_Memory_New_134 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
namespace bnet_UgcMtxPurchaseFlow_ctor {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, unsigned int a3, bnet_UgcMtxPurchaseFlow_ctor::Stack16* s, void* a5, void* a6); };
}
// bnet_impl_Memory_New_118: allocate a 0x2e0-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* bnet_impl_Memory_New_118(void* a1, void* a2, unsigned int* a3, void const* a4, void* a5, void* a6)
{
    bnet_UgcMtxPurchaseFlow_ctor::Stack16 s;
    return new (bnet_impl_Memory_s_allocator(0x2e0)) bnet_UgcMtxPurchaseFlow_ctor::Obj(
        a1, a2, *a3, (s.m = _mm_loadu_ps((const float*)a4), &s), a5, a6);
}
}   // namespace ns_bnet_impl_Memory_New_134

// @f4 0x1426118b0
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest

// @f4 0x1426118e0
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest

// @f4 0x142611910
namespace ns_bnet_impl_Memory_New_135 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

class Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2
{
public:
    Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2* bnet_impl_Memory_New_119(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2))) Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_2(*a, b, *c, d, *e, f);
}
}   // namespace ns_bnet_impl_Memory_New_135

// @f4 0x1426119b0
namespace ns_bnet_impl_Memory_New_136 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor { public: _bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor(void*,void*,unsigned int,void*,void*); };
_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor* bnet_impl_Memory_New_120(void* const& first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_136

// @f4 0x142611a60
namespace ns_bnet_impl_Memory_PlacementNew_10 {
namespace bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Entitlement* bnet_impl_Memory_PlacementNew_10(void* ptr, const bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_10

// @f4 0x142611a90
namespace ns_bnet_impl_Memory_PlacementNew_11 {
struct Object_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement
{
    Object_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement(const Object_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement& other);   // copy ctor (copies [rdx] first)
    char data[8];
};

Object_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement* bnet_impl_Memory_PlacementNew_11(void* where, const Object_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement& other)
{
    return new (where) Object_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement(other);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_11

// @f4 0x142611ac0
namespace ns_bnet_impl_Memory_PlacementNew_12 {
namespace bnet_VCCS_Currency_Info_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Currency_Info_ctor::Entitlement* bnet_impl_Memory_PlacementNew_12(void* ptr, const bnet_VCCS_Currency_Info_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Currency_Info_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_12

// @f4 0x142611af0
namespace ns_bnet_impl_Memory_PlacementNew_13 {
namespace bnet_VCCS_Currency_Info_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Currency_Info_ctor::Entitlement* bnet_impl_Memory_PlacementNew_13(void* ptr, const bnet_VCCS_Currency_Info_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Currency_Info_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_13

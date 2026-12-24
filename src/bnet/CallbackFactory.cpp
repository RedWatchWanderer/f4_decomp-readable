// Functions of bnet/CallbackFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <chrono>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <string.h>
#include <utility>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdarg>

// @f4 0x1425aebe0
namespace ns_bnet_CallbackFactory_Create {
extern "C" {
    extern const void* const bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_EmptyTerminationCB_vftable[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_EmptyTerminationCB_vftable;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create

// @f4 0x1425aec80
namespace ns_bnet_CallbackFactory_Create_2 {
extern "C" {
    extern const void* const bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_EmptyTerminationCB_vftable[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_EmptyTerminationCB_vftable;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_2

// @f4 0x1425de230
namespace ns_bnet_CallbackFactory_Create_3 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_3[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_3;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_3

// @f4 0x1425de2d0
namespace ns_bnet_CallbackFactory_Create_4 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_3[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t fn;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), fn(o.fn)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_3;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet CallbackWrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_4

// @f4 0x1425de3a0
namespace ns_bnet_CallbackFactory_Create_5 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_2[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_2(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_2;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_2(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_5

// @f4 0x1425de440
namespace ns_bnet_CallbackFactory_Create_6 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_2[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_2(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_2;
    }
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_2(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_6

// @f4 0x1425ee200
namespace ns_bnet_CallbackFactory_Create_7 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_5[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_3(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_5;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_3(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_7

// @f4 0x1425ee2a0
namespace ns_bnet_CallbackFactory_Create_8 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_5[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_3(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_5;
    }
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_3(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_8

// @f4 0x1425ee370
namespace ns_bnet_CallbackFactory_Create_9 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_4[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_4(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_4;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_4(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_9

// @f4 0x1425ee410
namespace ns_bnet_CallbackFactory_Create_10 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_4[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_4(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_4;
    }
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_4(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_10

// @f4 0x1425f8c00
namespace ns_bnet_CallbackFactory_Create_11 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_6[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_5(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_6;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_5(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_11

// @f4 0x1425f8ca0
namespace ns_bnet_CallbackFactory_Create_12 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_6[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_5(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_6;
    }
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_5(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_12

// @f4 0x1425fd290
namespace ns_bnet_CallbackFactory_Create_13 {
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_8[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*bnet_impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = bnet_CallbackWrapper_vftable_8;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return bnet_impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void bnet_impl_UniquePtrFactory_Create_6(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_13(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    bnet_impl_UniquePtrFactory_Create_6(handler, callback);
    return handler;
}
}   // namespace ns_bnet_CallbackFactory_Create_13

// @f4 0x1425fd340
namespace ns_bnet_CallbackFactory_Create_14 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void* bnet_CallbackWrapper_vftable_8[];
void bnet_impl_UniquePtrFactory_Create_6(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = bnet_CallbackWrapper_vftable_8;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return bnet_impl_Memory_s_allocator(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: reasoned name 0x1425fd340
CallbackHandle CloneHttpResponseCallback(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    bnet_impl_UniquePtrFactory_Create_6(&out, copy);
    return out;
}
}   // namespace ns_bnet_CallbackFactory_Create_14

// @f4 0x1425fd420
namespace ns_bnet_CallbackFactory_Create_15 {
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_9[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*bnet_impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = bnet_CallbackWrapper_vftable_9;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return bnet_impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void bnet_impl_UniquePtrFactory_Create_7(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_15(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    bnet_impl_UniquePtrFactory_Create_7(handler, callback);
    return handler;
}
}   // namespace ns_bnet_CallbackFactory_Create_15

// @f4 0x1425fd4d0
namespace ns_bnet_CallbackFactory_Create_16 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<void_t, HttpResponseInfo>, lambda>, const CallbackWrapper&>:
// heap-copies a callback wrapper (vtables from the RTTI names in the exe) and hands it to UniquePtrFactory::Create.
// The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // allocator
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];               // ??_7?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@6B@
extern const void* const bnet_CallbackWrapper_vftable_9[];               // ??_7?$CallbackWrapper@...<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@6B@

namespace bnet_std
{
    struct void_t
    {
        __int64 m_value;
    };
}

namespace bnet
{

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo()
        {
            m_statusCode = -1;
            m_headersLength = 0;
            m_headers[0] = 0;
            m_bodyLength = 0;
            m_body[0] = 0;
        }

        __int64 m_statusCode;               // 000
        __int64 m_contentLength;            // 008
        unsigned __int64 m_headersLength;   // 010
        char m_headers[0x208];              // 018
        unsigned __int64 m_bodyLength;      // 220
        char m_body[0x200];                 // 228
    };

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr()
        {
            if (m_ptr)
                m_deleter(m_ptr);
        }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    struct VoidHttpCallback
    {
        VoidHttpCallback(const VoidHttpCallback& other)
            : m_vtable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m_context(other.m_context), m_dataSet(other.m_dataSet), m_result(other.m_result)
        {
        }

        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        bnet_std::void_t m_result;          // 018
        HttpResponseInfo m_info;            // 020
    };

    struct HttpResponseLambda
    {
        void* m_capture;
    };

    struct VoidHttpCallbackWrapper : public VoidHttpCallback
    {
        VoidHttpCallbackWrapper(const VoidHttpCallbackWrapper& other) : VoidHttpCallback(other)
        {
            m_vtable = bnet_CallbackWrapper_vftable_9;
            m_lambda = other.m_lambda;
        }

        HttpResponseLambda m_lambda;        // 448
    };

    UniquePtr<VoidHttpCallbackWrapper> bnet_impl_UniquePtrFactory_Create_7(VoidHttpCallbackWrapper* ptr);   // _impl::UniquePtrFactory::Create<T>

    UniquePtr<VoidHttpCallbackWrapper> bnet_CallbackFactory_Create_16(const VoidHttpCallbackWrapper& arg1)
    {
        return bnet_impl_UniquePtrFactory_Create_7(new (bnet_impl_Memory_s_allocator(sizeof(VoidHttpCallbackWrapper))) VoidHttpCallbackWrapper(arg1));
    }
}
}   // namespace ns_bnet_CallbackFactory_Create_16

// @f4 0x1425fd5b0
namespace ns_bnet_CallbackFactory_Create_17 {
// bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda> (vtable names from RTTI), as far as used here.
struct CallbackWrapper_1425fd5b0
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

typedef std::unique_ptr<CallbackWrapper_1425fd5b0, void (*)(CallbackWrapper_1425fd5b0*)> CallbackPtr;

CallbackWrapper_1425fd5b0* bnet_CallbackWrapper_ctor_2(void* a_memory, const CallbackWrapper_1425fd5b0& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_8(CallbackWrapper_1425fd5b0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_17(const CallbackWrapper_1425fd5b0& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator(0xe88);
	return bnet_impl_UniquePtrFactory_Create_8(memory ? bnet_CallbackWrapper_ctor_2(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_17

// @f4 0x1425fd610
namespace ns_bnet_CallbackFactory_Create_18 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocator
	extern const void* const bnet_CallbackWrapper_vftable_7;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> bnet_impl_UniquePtrFactory_Create_8(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &other);
			m_vftable = &bnet_CallbackWrapper_vftable_7;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> bnet_CallbackFactory_Create_18(const SessionAuthCallbackWrapper& arg1)
	{
		return bnet_impl_UniquePtrFactory_Create_8(new (bnet_impl_Memory_s_allocator(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace ns_bnet_CallbackFactory_Create_18

// @f4 0x142614450
namespace ns_bnet_CallbackFactory_Create_25 {
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_13[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*bnet_impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = bnet_CallbackWrapper_vftable_13;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return bnet_impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void bnet_impl_UniquePtrFactory_Create_12(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_25(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    bnet_impl_UniquePtrFactory_Create_12(handler, callback);
    return handler;
}
}   // namespace ns_bnet_CallbackFactory_Create_25

// @f4 0x142614500
namespace ns_bnet_CallbackFactory_Create_26 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void* bnet_CallbackWrapper_vftable_13[];
void bnet_impl_UniquePtrFactory_Create_12(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = bnet_CallbackWrapper_vftable_13;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return bnet_impl_Memory_s_allocator(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: placeholder name
CallbackHandle bnet_CallbackFactory_Create_26(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    bnet_impl_UniquePtrFactory_Create_12(&out, copy);
    return out;
}
}   // namespace ns_bnet_CallbackFactory_Create_26

// @f4 0x1426153c0
namespace ns_bnet_CallbackFactory_Create_27 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ChunkedUploadFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ChunkedUploadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_13(bnet::HttpResponseCallback* callback);

// Copies a bound ChunkedUploadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_27(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_13(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_27

// @f4 0x142615480
namespace ns_bnet_CallbackFactory_Create_28 {
struct UploadCallback;
struct CallbackAllocator;
struct CallbackStorage;

struct CallbackBinding
{
    UploadCallback* callback;
    void (*destroy)(UploadCallback*);
};

UploadCallback* bnet_impl_Memory_New_134(const UploadCallback* source, const UploadCallback* prototype,
                             CallbackAllocator* allocator, CallbackStorage* storage, uint32_t flags);
CallbackBinding* bnet_impl_UniquePtrFactory_Create_13(CallbackBinding* binding, UploadCallback* callback);

CallbackBinding* bnet_CallbackFactory_Create_28(CallbackBinding* binding, const UploadCallback* source,
                             CallbackAllocator* allocator, CallbackStorage* storage)
{
    UploadCallback* callback = bnet_impl_Memory_New_134(source, source, allocator, storage, 0);
    bnet_impl_UniquePtrFactory_Create_13(binding, callback);
    return binding;
}
}   // namespace ns_bnet_CallbackFactory_Create_28

// @f4 0x1426154e0
namespace ns_bnet_CallbackFactory_Create_29 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet {

class HttpResponseInfo;
class ChunkedUploadFlow;

template <class TKey, class TValue>
class Callback {
public:
    Callback(const Callback& other)
        : id(other.id),
          active(other.active),
          request(0),
          status(-1),
          body(0),
          hasBody(false),
          headers(0),
          hasHeaders(false) {}
    virtual ~Callback();

    uint64_t id;
    bool active;
    uint8_t pad11[0xf];
    void* request;
    int64_t status;
    uint64_t pad30;
    void* body;
    bool hasBody;
    uint8_t pad41[0x207];
    void* headers;
    bool hasHeaders;
    uint8_t pad251[0x1ff];
};

template <class TBase, class TOwner>
class CallbackBind : public TBase {
public:
    CallbackBind(const CallbackBind& other)
        : TBase(other), owner(other.owner), method(other.method), adjust(other.adjust) {}
    virtual ~CallbackBind();

    TOwner* owner;
    void* method;
    uint64_t adjust;
};

}

typedef bnet::CallbackBind<bnet::Callback<unsigned __int64, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> UploadCallback;

struct CallbackPtr {
    ~CallbackPtr();

    void* callback;
    void (*destroy)(void* callback);
};

CallbackPtr bnet_impl_UniquePtrFactory_Create_14(UploadCallback* callback);

// Clones a bound upload-progress callback into a new heap object and wraps it.
CallbackPtr bnet_CallbackFactory_Create_29(const UploadCallback& source) {
    void* memory = bnet_impl_Memory_s_allocator(sizeof(UploadCallback));
    UploadCallback* copy = memory ? new (memory) UploadCallback(source) : 0;
    return bnet_impl_UniquePtrFactory_Create_14(copy);
}
}   // namespace ns_bnet_CallbackFactory_Create_29

// @f4 0x1426155a0
namespace ns_bnet_CallbackFactory_Create_30 {
void* bnet_impl_Memory_New_136(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_14(void* self, void* value);

void* bnet_CallbackFactory_Create_30(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_136(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_14(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_30

// @f4 0x142618e20
namespace ns_bnet_CallbackFactory_Create_31 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class DownloadFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, DownloadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_15(bnet::HttpResponseCallback* callback);

// Copies a bound DownloadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_31(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_15(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_31

// @f4 0x142618ee0
namespace ns_bnet_CallbackFactory_Create_32 {
void* bnet_impl_Memory_New_145(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_15(void* self, void* value);

void* bnet_CallbackFactory_Create_32(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_145(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_15(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_32

// @f4 0x142618f40
namespace ns_bnet_CallbackFactory_Create_33 {
void* bnet_impl_Memory_New_146(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_16(void* self, void* value);

void* bnet_CallbackFactory_Create_33(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_146(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_16(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_33

// @f4 0x142618f70
namespace ns_bnet_CallbackFactory_Create_34 {
void* bnet_impl_Memory_New_147(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_16(void* self, void* value);

void* bnet_CallbackFactory_Create_34(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_147(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_16(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_34

// @f4 0x142618fd0
namespace ns_bnet_CallbackFactory_Create_35 {
void* bnet_impl_Memory_New_148(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_17(void* self, void* value);

void* bnet_CallbackFactory_Create_35(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_148(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_17(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_35

// @f4 0x142619000
namespace ns_bnet_CallbackFactory_Create_36 {
void* bnet_impl_Memory_New_149(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_17(void* self, void* value);

void* bnet_CallbackFactory_Create_36(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_149(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_17(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_36

// @f4 0x142619060
namespace ns_bnet_CallbackFactory_Create_37 {
void* bnet_impl_Memory_New_150(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_18(void* self, void* value);

void* bnet_CallbackFactory_Create_37(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_150(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_18(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_37

// @f4 0x142619090
namespace ns_bnet_CallbackFactory_Create_38 {
void* bnet_impl_Memory_New_151(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_18(void* self, void* value);

void* bnet_CallbackFactory_Create_38(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_151(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_18(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_38

// @f4 0x14264d050
namespace ns_bnet_CallbackFactory_Create_41 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ListLegalDocumentsFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ListLegalDocumentsFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_28(bnet::HttpResponseCallback* callback);

// Copies a bound ListLegalDocumentsFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_41(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_28(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_41

// @f4 0x14264d110
namespace ns_bnet_CallbackFactory_Create_42 {
void* bnet_impl_Memory_New_172(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_28(void* self, void* value);

void* bnet_CallbackFactory_Create_42(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_172(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_28(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_42

// @f4 0x14264d170
namespace ns_bnet_CallbackFactory_Create_43 {
void* bnet_impl_Memory_New_173(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_29(void* self, void* value);

void* bnet_CallbackFactory_Create_43(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_173(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_29(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_43

// @f4 0x14264d1a0
namespace ns_bnet_CallbackFactory_Create_44 {
void* bnet_impl_Memory_New_174(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_29(void* self, void* value);

void* bnet_CallbackFactory_Create_44(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_174(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_29(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_44

// @f4 0x1426512d0
namespace ns_bnet_CallbackFactory_Create_45 {
void* bnet_impl_Memory_New_182(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_30(void* self, void* value);

void* bnet_CallbackFactory_Create_45(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_182(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_30(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_45

// @f4 0x142651300
namespace ns_bnet_CallbackFactory_Create_46 {
void* bnet_impl_Memory_New_183(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_30(void* self, void* value);

void* bnet_CallbackFactory_Create_46(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_183(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_30(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_46

// @f4 0x142651360
namespace ns_bnet_CallbackFactory_Create_47 {
void* bnet_impl_Memory_New_184(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_31(void* self, void* value);

void* bnet_CallbackFactory_Create_47(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_184(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_31(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_47

// @f4 0x142651390
namespace ns_bnet_CallbackFactory_Create_48 {
void* bnet_impl_Memory_New_185(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_31(void* self, void* value);

void* bnet_CallbackFactory_Create_48(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_185(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_31(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_48

// @f4 0x142653c60
namespace ns_bnet_CallbackFactory_Create_49 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_33(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_49(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_33(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_49

// @f4 0x142653cc0
namespace ns_bnet_CallbackFactory_Create_50 {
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
class AnonymousAuthenticationFlow;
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
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::AnonymousAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_33(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_33(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_50

// @f4 0x142654740
namespace ns_bnet_CallbackFactory_Create_51 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_2(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_34(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_51(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_2(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_34(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_51

// @f4 0x1426547a0
namespace ns_bnet_CallbackFactory_Create_52 {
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
class SessionAnonymousCreateFlow;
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
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionAnonymousCreateFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_34(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_34(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_52

// @f4 0x142655130
namespace ns_bnet_CallbackFactory_Create_53 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackBind_ctor_3(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_35(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_53(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_35(memory ? bnet_CallbackBind_ctor_3(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_53

// @f4 0x142655190
namespace ns_bnet_CallbackFactory_Create_54 {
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
class SessionQuickCreateFlow;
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
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionQuickCreateFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_35(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_35(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_54

// @f4 0x142656540
namespace ns_bnet_CallbackFactory_Create_55 {
void* bnet_impl_Memory_New_198(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_36(void* self, void* value);

void* bnet_CallbackFactory_Create_55(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_198(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_36(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_55

// @f4 0x142656570
namespace ns_bnet_CallbackFactory_Create_56 {
void* bnet_impl_Memory_New_199(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_36(void* self, void* value);

void* bnet_CallbackFactory_Create_56(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_199(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_36(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_56

// @f4 0x1426565d0
namespace ns_bnet_CallbackFactory_Create_57 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_4(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_37(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_57(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_4(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_37(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_57

// @f4 0x142656630
namespace ns_bnet_CallbackFactory_Create_58 {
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
class UserCredentialsAuthenticationFlow;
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
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::UserCredentialsAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_37(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_37(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_58

// @f4 0x142657eb0
namespace ns_bnet_CallbackFactory_Create_59 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_38(bnet::HttpResponseCallback* callback);

// Copies a bound ExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_59(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_38(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_59

// @f4 0x142657f70
namespace ns_bnet_CallbackFactory_Create_60 {
void* bnet_impl_Memory_New_205(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_38(void* self, void* value);

void* bnet_CallbackFactory_Create_60(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_205(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_38(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_60

// @f4 0x142657fd0
namespace ns_bnet_CallbackFactory_Create_61 {
void* bnet_impl_Memory_New_206(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_39(void* self, void* value);

void* bnet_CallbackFactory_Create_61(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_206(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_39(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_61

// @f4 0x142658000
namespace ns_bnet_CallbackFactory_Create_62 {
void* bnet_impl_Memory_New_207(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_39(void* self, void* value);

void* bnet_CallbackFactory_Create_62(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_207(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_39(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_62

// @f4 0x142658060
namespace ns_bnet_CallbackFactory_Create_63 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_5(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_40(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_63(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_5(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_40(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_63

// @f4 0x1426580c0
namespace ns_bnet_CallbackFactory_Create_64 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_40(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_40(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_64

// @f4 0x14265a1c0
namespace ns_bnet_CallbackFactory_Create_65 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_6(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_41(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_65(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_6(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_41(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_65

// @f4 0x14265a220
namespace ns_bnet_CallbackFactory_Create_66 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_41(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_41(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_66

// @f4 0x14265aca0
namespace ns_bnet_CallbackFactory_Create_67 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t a_size);  // bnet SDK allocator hook

namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class HttpResponseInfo;
	class __virtual_inheritance UnlinkAccountFlow;

	template <class R, class A>
	class Callback;

	// Owning handle to a heap callback.
	template <class R, class A>
	class CallbackPtr
	{
	public:
		~CallbackPtr();

		Callback<R, A>* callback;  // 00
	};

	// A fixed text buffer with its length.
	template <size_t N>
	struct FixedText
	{
		FixedText() : length(0) { text[0] = 0; }

		uint64_t length;   // 00
		char     text[N];  // 08
	};

	template <class R, class A>
	class Callback  // src: RTTI
	{
	public:
		Callback(const Callback& a_rhs) :
			context(a_rhs.context),
			enabled(a_rhs.enabled),
			unk18(0),
			requestID(static_cast<uint64_t>(-1))
		{
		}

		virtual ~Callback();
		virtual R Invoke(const A& a_arg) = 0;
		virtual CallbackPtr<R, A> Clone() const = 0;

		static void* operator new(size_t a_size) throw() { return bnet_impl_Memory_s_allocator_address(a_size); }
		static void operator delete(void* a_ptr);

		uint64_t       context;    // 008
		bool           enabled;    // 010
		uint64_t       unk18;      // 018
		uint64_t       requestID;  // 020
		uint64_t       unk28;      // 028
		FixedText<0x208> name;     // 030
		FixedText<0x200> detail;   // 240
	};

	template <class CB, class T>
	class CallbackBind;

	template <class R, class A, class T>
	class CallbackBind<Callback<R, A>, T> : public Callback<R, A>  // src: RTTI
	{
	public:
		typedef R (T::*Method)(const A&);

		CallbackBind(const CallbackBind& a_rhs) :
			Callback<R, A>(a_rhs),
			target(a_rhs.target),
			method(a_rhs.method)
		{
		}

		virtual R Invoke(const A& a_arg);
		virtual CallbackPtr<R, A> Clone() const;

		T*     target;  // 448
		Method method;  // 450
	};

	// Wraps a heap callback in an owning handle.
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> bnet_impl_UniquePtrFactory_Create_42(Callback<bnet_std::void_t, HttpResponseInfo>* a_callback);

	typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UnlinkAccountFlow> UnlinkResponseCallback;

	// src: reasoned - heap copy of an UnlinkAccountFlow HTTP response callback (RTTI names the classes)
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> bnet_CallbackFactory_Create_67(const UnlinkResponseCallback& a_callback)
	{
		return bnet_impl_UniquePtrFactory_Create_42(new UnlinkResponseCallback(a_callback));
	}
}
}   // namespace ns_bnet_CallbackFactory_Create_67

// @f4 0x14265ad60
namespace ns_bnet_CallbackFactory_Create_68 {
void* bnet_impl_Memory_New_214(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_42(void* self, void* value);

void* bnet_CallbackFactory_Create_68(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_214(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_42(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_68

// @f4 0x14265adc0
namespace ns_bnet_CallbackFactory_Create_69 {
void* bnet_impl_Memory_New_215(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_43(void* self, void* value);

void* bnet_CallbackFactory_Create_69(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_215(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_43(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_69

// @f4 0x14265adf0
namespace ns_bnet_CallbackFactory_Create_70 {
void* bnet_impl_Memory_New_216(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_43(void* self, void* value);

void* bnet_CallbackFactory_Create_70(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_216(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_43(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_70

// @f4 0x142661040
namespace ns_bnet_CallbackFactory_Create_71 {
void* bnet_impl_Memory_New_219(void* first, void* second, void* third, void* fourth, int flags);

struct Value
{
    Value(void* first, void* second, void* third);

    void* data;
};

void bnet_impl_UniquePtrFactory_Create_44(Value* value, void* source);

// Initialises the value from bnet_impl_Memory_New_219 of the arguments (the first is passed for both leading parameters).
Value::Value(void* first, void* second, void* third)
{
    bnet_impl_UniquePtrFactory_Create_44(this, bnet_impl_Memory_New_219(first, first, second, third, 0));
}
}   // namespace ns_bnet_CallbackFactory_Create_71

// @f4 0x142661070
namespace ns_bnet_CallbackFactory_Create_72 {
void* bnet_impl_Memory_New_220(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_44(void* self, void* value);

void* bnet_CallbackFactory_Create_72(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_220(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_44(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_72

// @f4 0x1426686d0
namespace ns_bnet_CallbackFactory_Create_73 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackBind_ctor_7(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_46(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_73(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_46(memory ? bnet_CallbackBind_ctor_7(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_73

// @f4 0x142668730
namespace ns_bnet_CallbackFactory_Create_74 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_46(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_46(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_74

// @f4 0x142669190
namespace ns_bnet_CallbackFactory_Create_75 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_8(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_47(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_75(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_8(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_47(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_75

// @f4 0x1426691f0
namespace ns_bnet_CallbackFactory_Create_76 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_47(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_47(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_76

// @f4 0x142669c00
namespace ns_bnet_CallbackFactory_Create_77 {
// The engine allocator the callback object is taken from.  src: reasoned name
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

// A holder that owns one callback object together with its release function.
// src: reasoned name
struct CallbackHolder {
    void* object;
    void (*release)(void*);
};

// The state word published while the callback is being attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Builds the bound callback and installs it on the holder.  src: reasoned name
extern "C" void* bnet_CallbackBind_ctor_9(void* memory, void* source);
extern "C" CallbackHolder* bnet_impl_UniquePtrFactory_Create_48(CallbackHolder* holder, void* callback);

extern "C" CallbackHolder* bnet_CallbackFactory_Create_77(CallbackHolder* holder, void* source)
{
    AttachState state = { 0 };
    void* callback = 0;
    void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
    if (memory)
        callback = bnet_CallbackBind_ctor_9(memory, source);
    bnet_impl_UniquePtrFactory_Create_48(holder, callback);
    return holder;
}
}   // namespace ns_bnet_CallbackFactory_Create_77

// @f4 0x142669c60
namespace ns_bnet_CallbackFactory_Create_78 {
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
class GameAccountExternalLinkConflictResolveFlow;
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
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkConflictResolveFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_48(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_48(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_78

// @f4 0x14266a680
namespace ns_bnet_CallbackFactory_Create_79 {
void* bnet_impl_Memory_New_229(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_49(void* self, void* value);

void* bnet_CallbackFactory_Create_79(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_229(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_49(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_79

// @f4 0x14266a6b0
namespace ns_bnet_CallbackFactory_Create_80 {
void* bnet_impl_Memory_New_230(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_49(void* self, void* value);

void* bnet_CallbackFactory_Create_80(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_230(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_49(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_80

// @f4 0x14266a710
namespace ns_bnet_CallbackFactory_Create_81 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_11(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_50(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_81(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_11(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_50(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_81

// @f4 0x14266a770
namespace ns_bnet_CallbackFactory_Create_82 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_50(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_50(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_82

// @f4 0x14266ba60
namespace ns_bnet_CallbackFactory_Create_83 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator_address(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, GameAccountExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_51(bnet::HttpResponseCallback* callback);

// Copies a bound GameAccountExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_83(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_51(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_83

// @f4 0x14266bb20
namespace ns_bnet_CallbackFactory_Create_84 {
struct HttpResponseCallback;
struct CallbackHandle;
struct CallbackStorage;
struct CallbackContext;

HttpResponseCallback* bnet_impl_Memory_New_235(const HttpResponseCallback* callback,
                                    const HttpResponseCallback* source,
                                    CallbackStorage* storage, CallbackContext* context,
                                    uint32_t flags);
CallbackHandle* bnet_impl_UniquePtrFactory_Create_51(CallbackHandle* handle, HttpResponseCallback* callback);

CallbackHandle* bnet_CallbackFactory_Create_84(CallbackHandle* handle, const HttpResponseCallback* source,
                              CallbackStorage* storage, CallbackContext* context)
{
    HttpResponseCallback* callback = bnet_impl_Memory_New_235(source, source, storage, context, 0);
    bnet_impl_UniquePtrFactory_Create_51(handle, callback);
    return handle;
}
}   // namespace ns_bnet_CallbackFactory_Create_84

// @f4 0x14266bb80
namespace ns_bnet_CallbackFactory_Create_85 {
// src: Reasoned allocator interface forwarding the caller's allocation context.
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, const void* source, void* allocationContext, void* allocationTag, unsigned flags);
extern void* bnet_CallbackBind_ctor_12(void* storage, const void* source);
extern void bnet_impl_UniquePtrFactory_Create_52(void* destination, void* value);

// src: Reasoned allocation and initialization of a wrapper.
void* bnet_CallbackFactory_Create_85(void* destination, const void* source, void* allocationContext, void* allocationTag)
{
    void* value = 0;
    void* storage = bnet_impl_Memory_s_allocator_address(0xE88, source, allocationContext, allocationTag, 0);
    if (storage)
        value = bnet_CallbackBind_ctor_12(storage, source);
    bnet_impl_UniquePtrFactory_Create_52(destination, value);
    return destination;
}
}   // namespace ns_bnet_CallbackFactory_Create_85

// @f4 0x14266bbe0
namespace ns_bnet_CallbackFactory_Create_86 {
extern "C" {
    extern void* (*const bnet_impl_Memory_s_allocator_address)(size_t);
    void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self, void const* src) throw(...);
    char bnet_CallbackBind_vftable_54[];
}

class HookedObject {};
namespace std {
template <class T, class D> class unique_ptr {
    T* m_p; D m_d;
public:
    unique_ptr() : m_p(0), m_d(0) {}
    unique_ptr(unique_ptr const& o) : m_p(o.m_p), m_d(o.m_d) {}
    ~unique_ptr() { if (m_p) m_d(m_p); }
    unique_ptr& operator=(unique_ptr const& o) { m_p=o.m_p; m_d=o.m_d; return *this; }
};
}
typedef std::unique_ptr<HookedObject, void(__cdecl*)(HookedObject*)> UniqueObjPtr;
UniqueObjPtr MakeHookedObjectUniquePtr(HookedObject* p) throw(...);

namespace bnet {
struct CB {
    char m_pad[0xe70];
    void* f_e70; void* f_e78; void* f_e80;
    CB(CB const& src) throw(...)
    {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &src);
        *(void**)this = bnet_CallbackBind_vftable_54;
        f_e70 = src.f_e70; f_e78 = src.f_e78; f_e80 = src.f_e80;
    }
};
}

UniqueObjPtr bnet_CallbackFactory_Create_86(bnet::CB const& src)
{
    bnet::CB* obj = new (bnet_impl_Memory_s_allocator_address(0xe88)) bnet::CB(src);
    return MakeHookedObjectUniquePtr((HookedObject*)obj);
}
}   // namespace ns_bnet_CallbackFactory_Create_86

// @f4 0x14266cfe0
namespace ns_bnet_CallbackFactory_Create_87 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_13(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_53(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_87(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_13(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_53(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_87

// @f4 0x14266d040
namespace ns_bnet_CallbackFactory_Create_88 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_53(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_53(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_88

// @f4 0x14266dad0
namespace ns_bnet_CallbackFactory_Create_89 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackBind_ctor_14(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_54(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_89(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_54(memory ? bnet_CallbackBind_ctor_14(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_89

// @f4 0x14266db30
namespace ns_bnet_CallbackFactory_Create_90 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_54(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_54(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_90

// @f4 0x14266e560
namespace ns_bnet_CallbackFactory_Create_91 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_15(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_55(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_91(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_15(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_55(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_91

// @f4 0x14266e5c0
namespace ns_bnet_CallbackFactory_Create_92 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_55(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_55(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_92

// @f4 0x14266efe0
namespace ns_bnet_CallbackFactory_Create_93 {
// The base and bound vtables of the callback, and the engine callback allocator.
// src: RTTI, and the allocator is shared by every bnet callback clone
extern "C" char bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern "C" char bnet_CallbackBind_vftable_59[];
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

// The stack scratch the callback factory keeps while it builds the clone.
// src: reasoned name
struct CallbackAllocState {
    volatile int32_t state;   // 0x00
    uint8_t pad04[12];        // 0x04
};

// The base half of the callback object: its vtable, the handler it copies from
// the source and the fields a fresh clone clears.  src: RTTI (bnet::Callback)
struct CallbackBase {
    void* vptr;                        // 0x000
    void* field008;                    // 0x008
    bool field010;                     // 0x010
    uint8_t pad011[7];                 // 0x011
    void* field018;                    // 0x018
    uint64_t field020;                 // 0x020
    uint8_t pad028[8];                 // 0x028
    void* field030;                    // 0x030
    bool field038;                     // 0x038
    uint8_t pad039[0x240 - 0x039];     // 0x039
    void* field240;                    // 0x240
    bool field248;                     // 0x248
    uint8_t pad249[0x448 - 0x249];     // 0x249

    CallbackBase(const CallbackBase& source)
        : vptr(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable)
        , field008(source.field008)
        , field010(source.field010)
        , field018(0)
        , field020(0xFFFFFFFFFFFFFFFFull)
        , field030(0)
        , field038(0)
        , field240(0)
        , field248(0)
    {
    }
};

// The bound callback: the base half plus the three pointers that bind it to the
// flow object.  src: RTTI (bnet::CallbackBind)
struct CallbackBind : CallbackBase {
    void* field448;   // 0x448
    void* field450;   // 0x450
    void* field458;   // 0x458

    CallbackBind(const CallbackBind& source)
        : CallbackBase(source)
    {
        vptr = bnet_CallbackBind_vftable_59;
        field448 = source.field448;
        field450 = source.field450;
        field458 = source.field458;
    }

    // The clone is taken from the engine's callback allocator.  src: reasoned name
    static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator_address(size); }
};

// Installs a callback object into the holder.  src: reasoned name
extern "C" void* bnet_impl_UniquePtrFactory_Create_56(void* holder, void* object);

// Clones the source callback and installs the clone in the holder.
// src: reasoned name
void* bnet_CallbackFactory_Create_93(void* self, const CallbackBind* source)
{
    CallbackAllocState state;
    state.state = 0;

    CallbackBind* copy = new CallbackBind(*source);

    bnet_impl_UniquePtrFactory_Create_56(self, copy);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_93

// @f4 0x14266f0a0
namespace ns_bnet_CallbackFactory_Create_94 {
void* bnet_impl_Memory_New_245(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_56(void* self, void* value);

void* bnet_CallbackFactory_Create_94(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_245(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_56(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_94

// @f4 0x142686b00
namespace ns_bnet_CallbackFactory_Create_95 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class UgcMtxPurchaseFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, UgcMtxPurchaseFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_57(bnet::HttpResponseCallback* callback);

// Copies a bound UgcMtxPurchaseFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_95(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_57(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_95

// @f4 0x142686bc0
namespace ns_bnet_CallbackFactory_Create_96 {
void* bnet_impl_Memory_New_248(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_57(void* self, void* value);

void* bnet_CallbackFactory_Create_96(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_248(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_57(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_96

// @f4 0x142686c20
namespace ns_bnet_CallbackFactory_Create_97 {
void* bnet_impl_Memory_New_249(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_58(void* self, void* value);

void* bnet_CallbackFactory_Create_97(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_249(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_58(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_97

// @f4 0x142686c50
namespace ns_bnet_CallbackFactory_Create_98 {
void* bnet_impl_Memory_New_250(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_58(void* self, void* value);

void* bnet_CallbackFactory_Create_98(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_250(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_58(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_98

// @f4 0x1426ba590
namespace ns_bnet_CallbackFactory_Create_99 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);
extern "C" void bnet_impl_UniquePtrFactory_Create_60(void* dst, void* ptr);

namespace bnet {

class FileChunk;
class HttpResponseInfo;
class LegalDocument;

template <class T>
class UniquePtr {
public:
    T* ptr;
    UniquePtr(T* p);
    ~UniquePtr();
};

struct SubStruct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t pad[0x1ff];

    SubStruct() : unk00(0), unk08(0) {}
};

struct TimerStruct {
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    int64_t unk30;   // +0x30
    uint64_t pad38;

    TimerStruct() : unk18(0), unk20(0), unk28(0), unk30(-1) {}
};

template <class R, class Arg>
class Callback {
public:
    virtual ~Callback() {}

    uint64_t unk08;  // +0x08
    uint8_t unk10;   // +0x10
    uint8_t pad11[7];
    TimerStruct timer; // +0x18
    SubStruct sub1;  // +0x40
    uint64_t pad248;
    SubStruct sub2;  // +0x250

    Callback(const Callback& other)
        : unk08(other.unk08),
          unk10(other.unk10) {}
};

template <class Base, class T>
class CallbackBind : public Base {
public:
    uint64_t unk458; // +0x458
    uint64_t unk460; // +0x460

    CallbackBind(const CallbackBind& other)
        : Base(other), unk458(other.unk458), unk460(other.unk460) {}

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }
    void operator delete(void*) {}
};

} // namespace bnet

typedef bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo> CallbackType;
typedef bnet::CallbackBind<CallbackType, bnet::LegalDocument> CallbackBindType;

template <>
bnet::UniquePtr<CallbackType>::UniquePtr(CallbackType* p) {
    bnet_impl_UniquePtrFactory_Create_60(this, p);
}

// src: placeholder (unknown symbol)
bnet::UniquePtr<CallbackType> bnet_CallbackFactory_Create_99(const CallbackBindType* src) {
    return bnet::UniquePtr<CallbackType>(new CallbackBindType(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_99

// @f4 0x1426ba650
namespace ns_bnet_CallbackFactory_Create_100 {
void* bnet_impl_Memory_New_254(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_60(void* self, void* value);

void* bnet_CallbackFactory_Create_100(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_254(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_60(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_100

// @f4 0x1426bca20
namespace ns_bnet_CallbackFactory_Create_101 {
void* bnet_impl_Memory_New_256(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_61(void* self, void* value);

void* bnet_CallbackFactory_Create_101(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_256(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_61(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_101

// @f4 0x1426bca50
namespace ns_bnet_CallbackFactory_Create_102 {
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

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_61(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_61(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_102

// @f4 0x1426bcb30
namespace ns_bnet_CallbackFactory_Create_103 {
void* bnet_impl_Memory_New_257(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_62(void* self, void* value);

void* bnet_CallbackFactory_Create_103(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_257(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_62(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_103

// @f4 0x1426bcb60
namespace ns_bnet_CallbackFactory_Create_104 {
void* bnet_impl_Memory_New_258(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_62(void* self, void* value);

void* bnet_CallbackFactory_Create_104(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_258(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_62(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_104

// @f4 0x1426bcbc0
namespace ns_bnet_CallbackFactory_Create_105 {
void* bnet_impl_Memory_New_259(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_63(void* self, void* value);

void* bnet_CallbackFactory_Create_105(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_259(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_63(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_105

// @f4 0x1426bcbf0
namespace ns_bnet_CallbackFactory_Create_106 {
void* bnet_impl_Memory_New_260(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_63(void* self, void* value);

void* bnet_CallbackFactory_Create_106(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_260(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_63(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_106

// @f4 0x1426bcc50
namespace ns_bnet_CallbackFactory_Create_107 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_15[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_64(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_15;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_64(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_107

// @f4 0x1426bccf0
namespace ns_bnet_CallbackFactory_Create_108 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_15[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_64(void* self, void* cb);
}

template<size_t Cap>
struct RespText {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_15;
    }
};


struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_64(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_108

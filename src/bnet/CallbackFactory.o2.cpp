// Functions of bnet/CallbackFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x142608230
namespace ns_bnet_CallbackFactory_Create_19 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_11[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_9(void* self, void* cb);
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
        vtbl = bnet_CallbackWrapper_vftable_11;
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
    bnet_impl_UniquePtrFactory_Create_9(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_19

// @f4 0x1426082d0
namespace ns_bnet_CallbackFactory_Create_20 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_11[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_9(void* self, void* cb);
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
        vtbl = bnet_CallbackWrapper_vftable_11;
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
    bnet_impl_UniquePtrFactory_Create_9(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_20

// @f4 0x1426083a0
namespace ns_bnet_CallbackFactory_Create_21 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_10[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_10(void* self, void* cb);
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
        vtbl = bnet_CallbackWrapper_vftable_10;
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
    bnet_impl_UniquePtrFactory_Create_10(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_21

// @f4 0x142608440
namespace ns_bnet_CallbackFactory_Create_22 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_10[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_10(void* self, void* cb);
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
        vtbl = bnet_CallbackWrapper_vftable_10;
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
    bnet_impl_UniquePtrFactory_Create_10(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_22

// @f4 0x142608510
namespace ns_bnet_CallbackFactory_Create_23 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_12[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_11(void* self, void* cb);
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
        vtbl = bnet_CallbackWrapper_vftable_12;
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
    bnet_impl_UniquePtrFactory_Create_11(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_23

// @f4 0x1426085b0
namespace ns_bnet_CallbackFactory_Create_24 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_12[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_11(void* self, void* cb);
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
        vtbl = bnet_CallbackWrapper_vftable_12;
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
    bnet_impl_UniquePtrFactory_Create_11(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_24

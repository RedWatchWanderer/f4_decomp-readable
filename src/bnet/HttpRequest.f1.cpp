// Functions of bnet/HttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>
#include <algorithm>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>
#include <stdexcept>
#include <stdlib.h>
#include <type_traits>
#include <stddef.h>
#include <chrono>

// @f4 0x14260ca10
namespace ns_bnet_HttpRequest_AddUserAgentHeader {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader

// @f4 0x14260f250
namespace ns_bnet_HttpRequest_SetResponseInfo {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x20];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo

// @f4 0x142623100
namespace ns_bnet_HttpRequest_AddUserAgentHeader_2 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_2

// @f4 0x142623b80
namespace ns_bnet_HttpRequest_SetResponseInfo_2 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_2

// @f4 0x142625ff0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_3 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_3

// @f4 0x142626830
namespace ns_bnet_HttpRequest_SetResponseInfo_3 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_3

// @f4 0x1426282b0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_4 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_4

// @f4 0x142628a10
namespace ns_bnet_HttpRequest_SetResponseInfo_4 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x20];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_4

// @f4 0x142629ce0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_5 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_5

// @f4 0x14262a160
namespace ns_bnet_HttpRequest_SetResponseInfo_5 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_5

// @f4 0x14262ab10
namespace ns_bnet_HttpRequest_AddUserAgentHeader_6 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_6

// @f4 0x14262b030
namespace ns_bnet_HttpRequest_SetResponseInfo_6 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_6

// @f4 0x14262cc50
namespace ns_bnet_HttpRequest_AddUserAgentHeader_7 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_7

// @f4 0x14262d180
namespace ns_bnet_HttpRequest_SetResponseInfo_7 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_7

// @f4 0x14262e7e0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_8 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_8

// @f4 0x14262ebd0
namespace ns_bnet_HttpRequest_SetResponseInfo_8 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_8

// @f4 0x14262fde0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_9 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_9

// @f4 0x142630440
namespace ns_bnet_HttpRequest_SetResponseInfo_9 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_9

// @f4 0x142632090
namespace ns_bnet_HttpRequest_AddUserAgentHeader_10 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_10

// @f4 0x142632780
namespace ns_bnet_HttpRequest_SetResponseInfo_10 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_10

// @f4 0x142633f00
namespace ns_bnet_HttpRequest_AddUserAgentHeader_11 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_11

// @f4 0x142634650
namespace ns_bnet_HttpRequest_SetResponseInfo_11 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_11

// @f4 0x142635e10
namespace ns_bnet_HttpRequest_AddUserAgentHeader_12 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_12

// @f4 0x142636420
namespace ns_bnet_HttpRequest_SetResponseInfo_12 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_12

// @f4 0x142637930
namespace ns_bnet_HttpRequest_AddUserAgentHeader_13 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_13

// @f4 0x142637dc0
namespace ns_bnet_HttpRequest_SetResponseInfo_13 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_13

// @f4 0x142638d80
namespace ns_bnet_HttpRequest_AddUserAgentHeader_14 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_14

// @f4 0x142639300
namespace ns_bnet_HttpRequest_SetResponseInfo_14 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_14

// @f4 0x14263b850
namespace ns_bnet_HttpRequest_AddUserAgentHeader_15 {
// bnet_HttpRequest_AddUserAgentHeader: HttpRequest::AddUserAgentHeader(GlobalInfo const&).
// Adds the "User-Agent" header, built from the client global info, to the request.

struct GlobalInfo;

extern char string_2814[];              // header name text
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);      // operator delete

extern unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* text);
extern void bnet_impl_detail_FixedString_Append_23(void* string, const wchar_t* text, unsigned long long length);

// Fixed-capacity wide string with inline storage, as used by the HTTP layer.
struct HttpHeaderValue
{
    void* mData;                 // +0x00
    wchar_t mBuffer[4058];       // +0x08

    ~HttpHeaderValue()
    {
        if (mData)
            bnet_impl_detail_ToValue_ctor_helper(mData);
    }
};

extern HttpHeaderValue bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const GlobalInfo& info);

// The heap block of the header's name.
struct WideBlock
{
    void* mFirst;
    void* mLast;
    void* mEnd;

    WideBlock() : mFirst(0), mLast(0), mEnd(0) {}
    ~WideBlock()
    {
        if (mFirst)
            bnet_impl_detail_ToValue_ctor_helper(mFirst);
    }
};

struct HttpHeaderName
{
    WideBlock mData;
    unsigned long long mLength;
    wchar_t mBuffer[48];

    explicit HttpHeaderName(const wchar_t* text) : mLength(0)
    {
        mBuffer[0] = 0;
        mData.mLast = mData.mFirst;
        bnet_impl_detail_FixedString_Append_23(this, text, bnet_impl_StringUtil_CodePointLength_wchar_t(text));
    }
};

extern void bnet_BaseHttpRequest_AddHeader(void* request, HttpHeaderName&& key, HttpHeaderValue&& value);

void bnet_HttpRequest_AddUserAgentHeader(void* self, const GlobalInfo& info)
{
    bnet_BaseHttpRequest_AddHeader(self, HttpHeaderName((const wchar_t*)string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(info));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_15

// @f4 0x14263bf30
namespace ns_bnet_HttpRequest_SetResponseInfo_15 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_15

// @f4 0x14263eb00
namespace ns_bnet_HttpRequest_AddUserAgentHeader_16 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_16

// @f4 0x14263f380
namespace ns_bnet_HttpRequest_SetResponseInfo_16 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x350];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_16

// @f4 0x14264cb30
namespace ns_bnet_HttpRequest_AddUserAgentHeader_17 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_17

// @f4 0x14264ce70
namespace ns_bnet_HttpRequest_SetResponseInfo_17 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x20];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_17

// @f4 0x1426508a0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_18 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_18

// @f4 0x142651050
namespace ns_bnet_HttpRequest_SetResponseInfo_18 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_18

// @f4 0x14265e020
namespace ns_bnet_HttpRequest_AddUserAgentHeader_19 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_19

// @f4 0x14265e4e0
namespace ns_bnet_HttpRequest_SetResponseInfo_19 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_19

// @f4 0x14265fb00
namespace ns_bnet_HttpRequest_AddUserAgentHeader_20 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_20

// @f4 0x14265ff50
namespace ns_bnet_HttpRequest_SetResponseInfo_20 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_20

// @f4 0x142660960
namespace ns_bnet_HttpRequest_AddUserAgentHeader_21 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_21

// @f4 0x142660d90
namespace ns_bnet_HttpRequest_SetResponseInfo_21 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_21

// @f4 0x142665ad0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_22 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_22

// @f4 0x142666610
namespace ns_bnet_HttpRequest_SetResponseInfo_22 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_22

// @f4 0x1426680d0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_23 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_23

// @f4 0x142668440
namespace ns_bnet_HttpRequest_SetResponseInfo_23 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x810];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_23

// @f4 0x142671510
namespace ns_bnet_HttpRequest_AddUserAgentHeader_24 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_24

// @f4 0x142671d10
namespace ns_bnet_HttpRequest_SetResponseInfo_24 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_24

// @f4 0x142673b20
namespace ns_bnet_HttpRequest_AddUserAgentHeader_25 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_25

// @f4 0x142674300
namespace ns_bnet_HttpRequest_SetResponseInfo_25 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x7e0];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_25

// @f4 0x142685350
namespace ns_bnet_HttpRequest_AddUserAgentHeader_26 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_26

// @f4 0x142685880
namespace ns_bnet_HttpRequest_SetResponseInfo_26 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_26

// @f4 0x142686440
namespace ns_bnet_HttpRequest_AddUserAgentHeader_27 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_27

// @f4 0x1426868a0
namespace ns_bnet_HttpRequest_SetResponseInfo_27 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_27

// @f4 0x14268c3f0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_28 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_28

// @f4 0x14268cbf0
namespace ns_bnet_HttpRequest_SetResponseInfo_28 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_28

// @f4 0x142690e70
namespace ns_bnet_HttpRequest_AddUserAgentHeader_29 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_29

// @f4 0x142691860
namespace ns_bnet_HttpRequest_SetResponseInfo_29 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x40];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_29

// @f4 0x142693ca0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_30 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_30

// @f4 0x142694310
namespace ns_bnet_HttpRequest_SetResponseInfo_30 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_30

// @f4 0x142695cb0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_31 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_31

// @f4 0x1426966e0
namespace ns_bnet_HttpRequest_SetResponseInfo_31 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_31

// @f4 0x142697e20
namespace ns_bnet_HttpRequest_AddUserAgentHeader_32 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_32

// @f4 0x142698140
namespace ns_bnet_HttpRequest_SetResponseInfo_32 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x28];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_32

// @f4 0x14269af80
namespace ns_bnet_HttpRequest_AddUserAgentHeader_33 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_33

// @f4 0x14269bca0
namespace ns_bnet_HttpRequest_SetResponseInfo_33 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_33

// @f4 0x14269d520
namespace ns_bnet_HttpRequest_AddUserAgentHeader_34 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_34

// @f4 0x14269df20
namespace ns_bnet_HttpRequest_SetResponseInfo_34 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_34

// @f4 0x1426bbfe0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_35 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_35

// @f4 0x1426bc440
namespace ns_bnet_HttpRequest_SetResponseInfo_35 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_35

// @f4 0x1426c1fd0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_36 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_36

// @f4 0x1426c23b0
namespace ns_bnet_HttpRequest_SetResponseInfo_36 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_36

// @f4 0x1426c4310
namespace ns_bnet_HttpRequest_AddUserAgentHeader_37 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_37

// @f4 0x1426c48e0
namespace ns_bnet_HttpRequest_SetResponseInfo_37 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_37

// @f4 0x1426c6ee0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_38 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_38

// @f4 0x1426c7380
namespace ns_bnet_HttpRequest_SetResponseInfo_38 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_38

// @f4 0x1426da1c0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_39 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_39

// @f4 0x1426da8a0
namespace ns_bnet_HttpRequest_SetResponseInfo_39 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0xa48];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_39

// @f4 0x1426dc6f0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_40 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_40

// @f4 0x1426dcad0
namespace ns_bnet_HttpRequest_SetResponseInfo_40 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_40

// @f4 0x1426dd900
namespace ns_bnet_HttpRequest_AddUserAgentHeader_41 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_41

// @f4 0x1426ddc40
namespace ns_bnet_HttpRequest_SetResponseInfo_41 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x68];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_41

// @f4 0x1426de020
namespace ns_bnet_HttpRequest_AddUserAgentHeader_42 {
extern "C" {
    extern const wchar_t string_2814[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_23(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_23(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(string_2814), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_42

// @f4 0x1426de500
namespace ns_bnet_HttpRequest_SetResponseInfo_42 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_14(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_14(this, o.buf, o.len);
    }
};

struct RawBody {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct HttpResp {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_14(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_42

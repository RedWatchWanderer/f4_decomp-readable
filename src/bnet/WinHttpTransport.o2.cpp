// Functions of bnet/WinHttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1426b69f0
namespace ns_bnet_WinHttpTransport_ctor {
struct OptionalTimeout
{
    int64_t duration;
    uint8_t hasValue;

    ~OptionalTimeout()
    {
        if (hasValue != 0)
            hasValue = 0;
    }
};

struct OptionalRaw
{
    int64_t duration;
    uint8_t hasValue;
};

extern char bnet_WinHttpTransport_vftable[];
extern char bnet_WinHttpTransport_vftable_2[];

void bnet_HttpTransport_ctor(void*, void*, void*, void*);

void* bnet_WinHttpTransport_ctor(void* self, void* request, void* onOperationCompleted, OptionalTimeout timeout)
{
    OptionalRaw accum;
    accum.hasValue = timeout.hasValue;
    if (accum.hasValue != 0)
        accum.duration = timeout.duration;

    bnet_HttpTransport_ctor(self, request, onOperationCompleted, &accum);

    ((void**)self)[0] = &bnet_WinHttpTransport_vftable;
    *(void**)((uint8_t*)self + 0x18) = &bnet_WinHttpTransport_vftable_2;

    int zero = 0;
    *(uint64_t*)((uint8_t*)self + 0x78) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x80), zero);
    *((uint8_t*)self + 0x84) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x88), zero);
    _InterlockedExchange((long*)((uint8_t*)self + 0x8c), zero);
    *(uint32_t*)((uint8_t*)self + 0x90) = 0;
    *(uint64_t*)((uint8_t*)self + 0x98) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa8) = 0;
    *(uint64_t*)((uint8_t*)self + 0xb0) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1058) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1060) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1068) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1070) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3018) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3020) = 0xa2;
    *(uint32_t*)((uint8_t*)self + 0x3028) = 0xffffffff;

    return self;
}
}   // namespace ns_bnet_WinHttpTransport_ctor

// @f4 0x1426b6d90
namespace ns_bnet_WinHttpTransport_dtor {
extern char bnet_WinHttpTransport_vftable[],bnet_WinHttpTransport_vftable_2[];
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_HttpTransport_dtor(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
struct OperationView {void* vtable; unsigned __int64 field08,field10,field18,field20;};
struct HttpStorage {void* vtable;unsigned __int64 field08,field10;OperationView operation;unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; ~HttpStorage(){bnet_HttpTransport_dtor(this);}};
struct ByteBuffer {char* begin;char* end;char* capacity;unsigned __int64 count;~ByteBuffer(){if(begin!=end)end=begin;count=0;if(begin){bnet_impl_detail_ToValue_ctor_helper_address(begin);begin=0;end=0;capacity=0;}}};
class bnet_WinHttpTransport_dtor:public HttpStorage {public:ByteBuffer incoming;char transferBuffer[4000];ByteBuffer outgoing;~bnet_WinHttpTransport_dtor();};
// src: RTTI WinHttpTransport destructor, 0x1426b6d90
bnet_WinHttpTransport_dtor::~bnet_WinHttpTransport_dtor(){vtable=bnet_WinHttpTransport_vftable;operation.vtable=bnet_WinHttpTransport_vftable_2;bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(&operation);}
}   // namespace ns_bnet_WinHttpTransport_dtor

// @f4 0x1426b6f30
namespace ns_bnet_WinHttpTransport_AbortRequest {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();

struct Cls {
    uint8_t unk00[0x78];
    void* handle;
    volatile long flag80;
    uint8_t unk84[0x8];
    volatile long flag8c;
    uint32_t err90;
};

extern "C" void bnet_WinHttpTransport_AbortRequest(Cls* self)
{
    if (self->handle == nullptr) {
        return;
    }
    long prev = _InterlockedExchange(&self->flag80, 1);
    if (prev != 0) {
        return;
    }
    if (WinHttpCloseHandle(self->handle)) {
        return;
    }
    uint32_t err = GetLastError();
    if (self->err90 == 0 && err != 0) {
        self->err90 = err;
        bnet_WinHttpTransport_AbortRequest(self);
    }
    _InterlockedExchange(&self->flag8c, 0);
}
}   // namespace ns_bnet_WinHttpTransport_AbortRequest

// @f4 0x1426b80d0
namespace ns_bnet_WinHttpTransport_OnReadComplete {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* handle, uint32_t* available);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" void bnet_WinHttpTransport_AbortRequest(void* self);

struct Cls {
    uint8_t unk00[0x78];
    void* handle;
    uint8_t unk80[0x10];
    uint32_t lastError;
};

extern "C" void bnet_WinHttpTransport_OnReadComplete(Cls* self)
{
    if (WinHttpQueryDataAvailable(self->handle, nullptr) == 0) {
        uint32_t err = GetLastError();
        if (self->lastError == 0 && err != 0) {
            self->lastError = err;
            bnet_WinHttpTransport_AbortRequest(self);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnReadComplete

// @f4 0x1426b8330
namespace ns_bnet_WinHttpTransport_OnSendRequestComplete {
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(void* request, void* reserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
struct Request {
    char pad00[0x78];
    void* handle;     // 78
    char pad80[0x10];
    uint32_t error;   // 90
};
void bnet_WinHttpTransport_AbortRequest(Request* request);

// Starts receiving the response; on a first failure records the error and reports it (bnet_WinHttpTransport_AbortRequest).
void bnet_WinHttpTransport_OnSendRequestComplete(Request* request)
{
    if (!WinHttpReceiveResponse(request->handle, 0)) {
        unsigned long error = GetLastError();
        if (!request->error && error) {
            request->error = error;
            bnet_WinHttpTransport_AbortRequest(request);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnSendRequestComplete

// @f4 0x1426b8c30
namespace ns_bnet_WinHttpTransport_StatusCallback {
struct Req {
    char pad_00[0x78];
    void* m_handle;
    volatile long m_lock;
    char pad_84[8];
    volatile long m_error;
    char pad_90[0x2f88];
    long long m_total;
    char pad_3020[8];
    long m_received;
};

extern "C" long long bnet_WinHttpTransport_GetChunkSize(Req*, long long);
extern "C" void bnet_WinHttpTransport_OnDataAvailable(Req*, unsigned int);
extern "C" void bnet_WinHttpTransport_OnHeadersAvailable(Req*);
extern "C" void bnet_WinHttpTransport_OnReadComplete(Req*, unsigned int);
extern "C" void bnet_WinHttpTransport_OnRequestError(Req*, void*);
extern "C" void bnet_WinHttpTransport_OnSendRequestComplete(Req*);
extern "C" bool bnet_WinHttpTransport_WriteNextChunk(Req*);

// WinHTTP status callback for an HTTP request: dispatches each status to its handler.
extern "C" void bnet_WinHttpTransport_StatusCallback(void*, Req* request,
                               unsigned int status, void* info,
                               unsigned int infoLength)
{
    if (!request)
        return;

    if (_InterlockedOr(&request->m_lock, 0) != 0 && status != 0x800 && status != 0x200000)
        return;

    switch (status) {
    case 0x40000: bnet_WinHttpTransport_OnDataAvailable(request, *(unsigned int*)info); return;
    case 0x20000: bnet_WinHttpTransport_OnHeadersAvailable(request); return;
    case 0x800:
        if (*(void**)info == request->m_handle) {
            _InterlockedExchange(&request->m_error, 0);
            request->m_handle = 0;
        }
        return;
    case 0x80000: bnet_WinHttpTransport_OnReadComplete(request, infoLength); return;
    case 0x100000:
        request->m_total += bnet_WinHttpTransport_GetChunkSize(request, request->m_received);
        if (!bnet_WinHttpTransport_WriteNextChunk(request)) bnet_WinHttpTransport_OnSendRequestComplete(request);
        return;
    case 0x200000: bnet_WinHttpTransport_OnRequestError(request, info); return;
    case 0x400000:
        if (!bnet_WinHttpTransport_WriteNextChunk(request)) bnet_WinHttpTransport_OnSendRequestComplete(request);
        return;
    default: return;
    }
}
}   // namespace ns_bnet_WinHttpTransport_StatusCallback

// @f4 0x1426b8d60
namespace ns_bnet_WinHttpTransport_WriteNextChunk {
typedef void* HINTERNET;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) int __stdcall WinHttpWriteData(HINTERNET hRequest, const void* lpBuffer, DWORD dwNumberOfBytesToWrite, DWORD* lpdwNumberOfBytesWritten);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void);

// A request body: its bytes and their count, sent in chunks of 32 KB.
class RequestBody {
public:
    virtual ~RequestBody();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual const unsigned char* GetData();     // 0x48
    const unsigned char* GetChunk(unsigned __int64 auiChunk) { return GetData() + (auiChunk << 15); }
    virtual unsigned __int64 GetSize();         // 0x50

    unsigned __int64 GetChunkCount() { return (GetSize() >> 15) + ((GetSize() & 0x7fff) > 0 ? 1 : 0); }
};

// The WinHTTP transport of a request.
class HttpTransport {
public:
    bool bnet_WinHttpTransport_WriteNextChunk();   // writes the next chunk of the body
    void bnet_WinHttpTransport_AbortRequest();   // reports the transport error

    unsigned char acHeader[0x48];
    RequestBody* pBody;      // 0x48
    unsigned char acData050[0x28];
    HINTERNET hRequest;                // 0x78
    unsigned char acData080[0x10];
    DWORD dwError;                     // 0x90
    unsigned char acData094[0x3028 - 0x94];
    int iChunk;                        // 0x3028
};

// src: reasoned name 0x1426b8d60: sends the next 32 KB chunk of the request body; false when all are sent.
bool HttpTransport::bnet_WinHttpTransport_WriteNextChunk()
{
    ++iChunk;
    if (iChunk >= static_cast<int>(pBody->GetChunkCount()))
        return false;
    const unsigned __int64 uiChunk = iChunk;
    unsigned __int64 uiSize = 0;
    const unsigned __int64 uiCount = pBody->GetChunkCount();
    if (uiChunk < uiCount) {
        if (uiChunk == uiCount - 1) {
            uiSize = pBody->GetSize() & 0x7fff;
            uiSize = uiSize == 0 ? 0x8000 : uiSize;
        } else {
            uiSize = 0x8000;
        }
    }
    if (!WinHttpWriteData(hRequest, pBody->GetChunk(uiChunk), static_cast<DWORD>(uiSize), 0)) {
        const DWORD dwLastError = GetLastError();
        if (dwError == 0 && dwLastError != 0) {
            dwError = dwLastError;
            bnet_WinHttpTransport_AbortRequest();
        }
    }
    return true;
}
}   // namespace ns_bnet_WinHttpTransport_WriteNextChunk

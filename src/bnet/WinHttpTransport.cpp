// Functions of bnet/WinHttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>

// @f4 0x1426b7120
namespace ns_bnet_WinHttpTransport_AddHeaders {
struct HttpHeader { char data[0x2040]; };

struct HeaderList {
    HttpHeader* heapData;
    HttpHeader* heapEnd;
    unsigned long long pad10;
    unsigned long long count;
    HttpHeader inlineData[1];

    HttpHeader* begin() { return heapData != heapEnd ? heapData : inlineData; }
    HttpHeader* end() { return heapData != heapEnd ? heapData + count : inlineData + count; }
};

struct Request {
    char pad[0x1198];
    HeaderList headers;
};

struct WinHttpTransport {
    char pad[0x48];
    Request* request;
};

bool WinHttpTransport_AddHeader(WinHttpTransport* transport, const HttpHeader* header);

bool bnet_WinHttpTransport_AddHeaders(WinHttpTransport* transport)
{
    HeaderList* list = &transport->request->headers;
    HttpHeader* it = list->begin();
    HttpHeader* end = list->end();
    for (; it != end; ++it) {
        if (!WinHttpTransport_AddHeader(transport, it))
            return false;
    }
    return true;
}
}   // namespace ns_bnet_WinHttpTransport_AddHeaders

// @f4 0x1426b7520
namespace ns_bnet_WinHttpTransport_DoAbort {
extern "C" void* imp_WinHttpCloseHandle;
extern "C" void* imp_GetLastError;
extern "C" void bnet_WinHttpTransport_AbortRequest(void* self);

struct Cls {
    uint8_t unk00[0x78];
    void* handle;
    volatile long unk80;
    uint8_t unk84[8];
    volatile long unk8c;
    uint32_t unk90;
};

extern "C" void bnet_WinHttpTransport_DoAbort(Cls* self)
{
    if (self->handle != nullptr) {
        long old = _InterlockedExchange(&self->unk80, 1);
        if (old == 0) {
            typedef int(__stdcall* CloseFn)(void*);
            int ok = reinterpret_cast<CloseFn>(imp_WinHttpCloseHandle)(self->handle);
            if (ok != 0) {
                return;
                _InterlockedExchange(&self->unk8c, 0);
            }
            typedef uint32_t(__stdcall* ErrFn)();
            uint32_t err = reinterpret_cast<ErrFn>(imp_GetLastError)();
            if (self->unk90 == 0 && err != 0) {
                self->unk90 = err;
                bnet_WinHttpTransport_AbortRequest(self);
            }
            _InterlockedExchange(&self->unk8c, 0);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_DoAbort

// @f4 0x1426b7580
namespace ns_bnet_WinHttpTransport_DoIsCompleted {
uint32_t bnet_WinHttpTransport_DoIsCompleted(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x84);
}
}   // namespace ns_bnet_WinHttpTransport_DoIsCompleted

// @f4 0x1426b7900
namespace ns_bnet_WinHttpTransport_DoStart {
namespace bnet {

// src: RTTI
class BaseHttpRequest {
public:
    virtual void UnmappedVirtual0();
    virtual void UnmappedVirtual1();
    virtual void UnmappedVirtual2();
    virtual void UnmappedVirtual3();
    virtual void UnmappedVirtual4();
    virtual const char* GetSetupErrorDetails(int first, int second); // src: setup error message
    virtual void UnmappedVirtual6();
    virtual void UnmappedVirtual7();
    virtual void UnmappedVirtual8();
    virtual void UnmappedVirtual9();
    virtual void UnmappedVirtual10();
    virtual const wchar_t* GetRequestTarget(); // src: setup error message

    // Unmapped request state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    int method; // src: request label lookup
};

// src: RTTI
class WinHttpTransport {
public:
    virtual void UnmappedVirtual0();
    virtual void StartRequest(); // src: checks setup status before dispatching the request

private:
    int64_t setupError; // src: setup error message
    // Unmapped transport state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    int64_t dispatchStatus; // src: status saved before dispatch
    uint64_t : 64;
    BaseHttpRequest* request; // src: setup error message
};

} // namespace bnet

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const wchar_t* const bnet_BaseHttpRequest_METHOD_STR[];

void bnet_HttpTransport_DoStart(bnet::WinHttpTransport* transport);
void bnet_WinHttpTransport_StartRequest(bnet::WinHttpTransport* transport);
const char* bnet_ToString_bnet_BNetError(int64_t error);
void bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char(int level, const char* format, ...);

void bnet::WinHttpTransport::StartRequest()
{
    bnet_HttpTransport_DoStart(this);
    if (_InterlockedOr64(&setupError, 0) != 0) {
        if (!bnet_Logger_s_logFct || bnet_Logger_s_minSeverity > 1 || bnet_Logger_s_maxDetail < 0) {
            return;
        }
        BaseHttpRequest* currentRequest = request;
        const wchar_t* methodName = bnet_BaseHttpRequest_METHOD_STR[currentRequest->method];
        const int64_t error = _InterlockedOr64(&setupError, 0);
        bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char(1, "Setup error %s in request [%ls %ls]: %s",
                      bnet_ToString_bnet_BNetError(error), methodName,
                      currentRequest->GetRequestTarget(),
                      currentRequest->GetSetupErrorDetails(0, 0));
    } else {
        dispatchStatus = _InterlockedOr64(&setupError, 0);
        bnet_WinHttpTransport_StartRequest(this);
    }
}
}   // namespace ns_bnet_WinHttpTransport_DoStart

// @f4 0x1426b7a40
namespace ns_bnet_WinHttpTransport_GetChunk {
class Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual char* Base();  // slot 9
};
struct Object {
    char pad00[0x48];
    Source* source;  // 48
};

// Address of 32 KB page index in the source's memory.
char* bnet_WinHttpTransport_GetChunk(Object* object, size_t index)
{
    return object->source->Base() + (index << 15);
}
}   // namespace ns_bnet_WinHttpTransport_GetChunk

// @f4 0x1426b7a60
namespace ns_bnet_WinHttpTransport_GetChunkCount {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual uint64_t unknown050();
};

struct Container
{
    uint8_t unknown000[0x48];
    Object* object;
};

uint64_t bnet_WinHttpTransport_GetChunkCount(Container* container)
{
    Object* object = container->object;
    uint64_t flags = object->unknown050();
    uint64_t above = (flags & 0x7fff) > 0;
    uint64_t value = object->unknown050();
    return (value >> 0xf) + above;
}
}   // namespace ns_bnet_WinHttpTransport_GetChunkCount

// @f4 0x1426b7aa0
namespace ns_bnet_WinHttpTransport_GetChunkSize {
// Where the data comes from; its eleventh virtual function reports the total size in bytes.
class DataSource {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual uint64_t GetSize() throw();
};

// The number of 0x8000-byte blocks needed for everything in the source.
static uint64_t CountBlocks(DataSource* source) throw()
{
    return (source->GetSize() >> 15) + ((source->GetSize() & 0x7FFF) > 0 ? 1 : 0);
}

struct BlockReader {
    uint32_t bnet_WinHttpTransport_GetChunkSize(uint64_t block) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    DataSource* source;
};

// The size of the given block: nothing past the end, what is left over for the last block, a full block otherwise.
uint32_t BlockReader::bnet_WinHttpTransport_GetChunkSize(uint64_t block) throw()
{
    uint64_t count = CountBlocks(source);
    if (block >= count) {
        return 0;
    }
    if (block == count - 1) {
        uint32_t rest = static_cast<uint32_t>(source->GetSize()) & 0x7FFF;
        if (rest == 0) {
            rest = 0x8000;
        }
        return rest;
    }
    return 0x8000;
}
}   // namespace ns_bnet_WinHttpTransport_GetChunkSize

// @f4 0x1426b7b90
namespace ns_bnet_WinHttpTransport_GetProgress {
template <class T>
inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }

class Provider
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual uint64_t GetValue();    // slot 10 (+0x50)
};

class Transport
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool IsDone();          // slot 5 (+0x28)
};

class Secondary
{
public:
    float bnet_WinHttpTransport_GetProgress();

    char pad00[0x30];
    Provider* provider;   // 0x30
    char pad38[0x2fc8];
    uint64_t counter;               // 0x3000
};

float Secondary::bnet_WinHttpTransport_GetProgress()
{
    Transport* primary = (Transport*)((char*)this - 0x18);
    float result = 0.0f;
    if (primary->IsDone())
        result = 1.0f;
    else if (provider->GetValue())
    {
        uint64_t c = counter;
        float maxRatio = 0.99f;
        float ratio = (float)c / (float)provider->GetValue();
        result = Min(ratio, maxRatio);
    }
    return result;
}
}   // namespace ns_bnet_WinHttpTransport_GetProgress

// @f4 0x1426b7e40
namespace ns_bnet_WinHttpTransport_OnDataAvailable {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

// bnet-style fixed string: std::vector<char> storage + length + inline buffer (see work/0x14268e6f0)
class FixedString
{
public:
    void bnet_impl_FixedVector_resize_9(size_t len);     // Resize
    char* data() { return m_data.empty() ? m_buffer : &m_data[0]; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct HttpRequest
{
    char pad0[0x78];
    void* request;                      // 0x78
    char pad80[0x90 - 0x80];
    uint32_t error;                     // 0x90
    char pad94[0x1058 - 0x94];
    FixedString response;     // 0x1058

    void bnet_WinHttpTransport_AbortRequest();               // finish
    void bnet_WinHttpTransport_OnDataAvailable(uint32_t count);
};

void HttpRequest::bnet_WinHttpTransport_OnDataAvailable(uint32_t count)
{
    if (count == 0)
    {
        bnet_WinHttpTransport_AbortRequest();
        return;
    }
    size_t offset = response.length();
    response.bnet_impl_FixedVector_resize_9(offset + count);
    if (!WinHttpReadData(request, response.data() + offset, count, 0))
    {
        unsigned long err = GetLastError();
        if (error == 0 && err != 0)
        {
            error = err;
            bnet_WinHttpTransport_AbortRequest();
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnDataAvailable

// @f4 0x1426b7f00
namespace ns_bnet_WinHttpTransport_OnHeadersAvailable {
// bnet::impl::Vector<uchar, StdAllocator<uchar>>: begin, end, capacity end.
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;

    void _Reserve(uint64_t uiCount);
};

// Byte buffer: inline storage while the vector is empty, the vector after it grows (guessed layout).
struct ByteVector : uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint64_t uiSize;
    uint8_t aInline[0xFA0];     // bnet_impl_FixedVector_resize_10 switches to the vector above 0xFA0 bytes
};

// Http request wrapper (guessed name); only the fields this function touches are named.
struct HttpRequest {
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    HINTERNET hRequest;
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint32_t uiError;
    uint32_t uiUnknown94;       // meaning unknown
    ByteVector kHeaders;
};

void bnet_WinHttpTransport_AbortRequest(HttpRequest* pRequest);
void bnet_impl_FixedVector_resize_10(ByteVector* pVector, uint64_t uiLength);

// src: reasoned: the WinHttp status callback calls it for WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE (0x20000)
void HttpRequest_OnHeadersAvailable(HttpRequest* pRequest)
{
    ByteVector* pBuffer = &pRequest->kHeaders;

    // Clear the header buffer, then append one zero byte.
    uint8_t* pBegin = pBuffer->pBegin;
    if (pBegin != pBuffer->pEnd)
        pBuffer->pEnd = pBegin;
    uint8_t* pEnd = pBuffer->pEnd;
    pBuffer->uiSize = 0;
    uint8_t ucValue = 0;

    if (pBegin != pEnd) {
        uint8_t* pValue = &ucValue;
        if (pValue >= pEnd || pBegin > pValue) {
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = ucValue;
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        } else {
            // The value lives inside the vector: keep its offset across a reallocation.
            ptrdiff_t iOffset = pValue - pBegin;
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = *(pBuffer->pBegin + iOffset);
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        }
    } else {
        uint8_t* pDest = pBuffer->aInline;
        if (pDest)
            *pDest = ucValue;
        ++pBuffer->uiSize;
    }

    DWORD uiLength = 0;
    WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, WINHTTP_NO_OUTPUT_BUFFER, &uiLength, WINHTTP_NO_HEADER_INDEX);
    DWORD uiLastError = GetLastError();
    if (uiLastError != ERROR_INSUFFICIENT_BUFFER && pRequest->uiError == 0 && uiLastError != 0) {
        pRequest->uiError = uiLastError;
        bnet_WinHttpTransport_AbortRequest(pRequest);
    }

    if (uiLength != 0) {
        bnet_impl_FixedVector_resize_10(pBuffer, uiLength);
        uint8_t* pData = pBuffer->pBegin;
        if (pData == pBuffer->pEnd)
            pData = pBuffer->aInline;
        if (pData) {
            if (!WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, pData, &uiLength, WINHTTP_NO_HEADER_INDEX)) {
                DWORD uiQueryError = GetLastError();
                if (pRequest->uiError == 0 && uiQueryError != 0) {
                    pRequest->uiError = uiQueryError;
                    bnet_WinHttpTransport_AbortRequest(pRequest);
                }
            }
        }
    }

    if (!WinHttpQueryDataAvailable(pRequest->hRequest, 0)) {
        DWORD uiDataError = GetLastError();
        if (pRequest->uiError == 0 && uiDataError != 0) {
            pRequest->uiError = uiDataError;
            bnet_WinHttpTransport_AbortRequest(pRequest);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnHeadersAvailable

// Functions of bnet/WinHttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <winhttp.h>

// @f4 0x1426b6fa0
namespace ns_bnet_WinHttpTransport_AddHeader {
namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};
}

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const wchar_t* bnet_WinHttpTransport_AddHeader_data;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pMemory);

uint64_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* pText);

// Wide bnet FixedString with N characters of inline storage; the heap vector is used once it has content.
struct VectorW {
    wchar_t* pFirst;
    wchar_t* pLast;
    wchar_t* pEnd;

    VectorW() : pFirst(0), pLast(0), pEnd(0) {}
    ~VectorW() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <uint32_t N>
struct FixedStringW {
    VectorW kVector;
    uint64_t uiSize;
    wchar_t aStorage[N];        // real inline buffer (Append caps at N - 1)

    FixedStringW() : uiSize(0) { aStorage[0] = 0; kVector.pLast = kVector.pFirst; }
    const wchar_t* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }
    uint64_t size() const { return uiSize; }
};

void bnet_impl_detail_FixedString_Append_59(FixedStringW<2000>* pString, const wchar_t* pText, uint64_t uiLength);

// Byte buffer: inline storage while the vector is empty (same shape as the FixedString above).
template <uint32_t N>
struct ByteBuffer {
    uint8_t* pFirst;
    uint8_t* pLast;
    uint8_t* pEnd;
    uint64_t uiSize;
    uint8_t aStorage[N];        // real inline buffer
};

// Fields of bnet::WinHttpTransport (layout from its constructor 0x1426b69f0); only what this function needs is named.
struct WinHttpTransport_1426b6fa0 {
    uint64_t uiUnknown00;       // Job vtable
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // Observable vtable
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
    HINTERNET hRequest;                     // +0x78
    uint64_t uiUnknown80;                   // meaning unknown
    uint64_t uiUnknown88;                   // meaning unknown
    uint32_t uiError;                       // +0x90
    uint32_t uiUnknown94;                   // meaning unknown
    ByteBuffer<0xFA0> kHeaders;   // +0x98
    ByteBuffer<0x1FA0> kBody;     // +0x1058 (guessed name)
    uint64_t uiUnknown3018;                 // meaning unknown
    int64_t iHeaderBytes;                   // +0x3020, starts at 0xa2 (guessed name)
    int32_t iUnknown3028;                   // meaning unknown
};

// A request header as name and value text (guessed; the inline sizes are guesses too).
struct HttpHeader {
    FixedStringW<48> kName;
    FixedStringW<48> kValue;
};

// src: reasoned: builds "name<separator>value" and hands it to WinHttpAddRequestHeaders
bool WinHttpTransport_AddHeader(WinHttpTransport_1426b6fa0* pTransport, const HttpHeader* pHeader)
{
    FixedStringW<2000> kLine;
    bnet_impl_detail_FixedString_Append_59(&kLine, pHeader->kName.c_str(), pHeader->kName.size());
    const wchar_t* pSeparator = bnet_WinHttpTransport_AddHeader_data;
    if (!pSeparator) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, string_2710, "Appending FixedString with nullptr");
    } else {
        bnet_impl_detail_FixedString_Append_59(&kLine, pSeparator, bnet_impl_StringUtil_CodePointLength_wchar_t(pSeparator));
    }
    bnet_impl_detail_FixedString_Append_59(&kLine, pHeader->kValue.c_str(), pHeader->kValue.size());
    int iLength = (int)kLine.size();
    pTransport->iHeaderBytes += iLength + 2;
    return WinHttpAddRequestHeaders(pTransport->hRequest, kLine.c_str(), iLength, WINHTTP_ADDREQ_FLAG_ADD_IF_NEW) != 0;
}
}   // namespace ns_bnet_WinHttpTransport_AddHeader

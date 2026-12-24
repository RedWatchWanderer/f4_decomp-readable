// Functions of bnet/Fingerprint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <string.h>
#include <algorithm>

// @f4 0x1425af9e0
namespace ns_bnet_Fingerprint_dtor {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;
extern "C" void CryptLibrary_Hasher_160_dtor(void* self);

extern "C" void bnet_Fingerprint_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x20);
    if (ptr != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(ptr);
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
        *reinterpret_cast<void**>(p + 0x28) = nullptr;
        *reinterpret_cast<void**>(p + 0x30) = nullptr;
    }
    CryptLibrary_Hasher_160_dtor(self);
}
}   // namespace ns_bnet_Fingerprint_dtor

// @f4 0x142648220
namespace ns_bnet_Fingerprint_ctor_bnet_Fingerprint {

struct Key
{
    Key();
    ~Key();

    uint64_t value;
};

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    uint16_t* first;
    uint16_t* last;
    uint16_t* end;
};

struct Text
{
    __forceinline Text(const Text& other) : length(0)
    {
        fixed[0] = 0;
        buffer.last = buffer.first;
        const uint64_t count = other.length;
        const uint16_t* first = other.buffer.first;
        const int64_t size = (reinterpret_cast<int64_t>(other.buffer.end) - reinterpret_cast<int64_t>(first)) >> 1;
        bnet_impl_detail_FixedString_Append_45(size != 0 ? first : other.fixed, count);
    }
    void bnet_impl_detail_FixedString_Append_45(const uint16_t* text, uint64_t length);

    TextBuffer buffer;
    uint64_t length;
    uint16_t fixed[1];
};

struct Entry
{
    __forceinline Entry(const Entry& source) : unk08(0), unk10(0), unk18(0), text(source.text) {}

    Key key;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    Text text;          // +0x20
};

__int64 bnet_Fingerprint_ctor_bnet_Fingerprint(Entry* dest, const Entry& source, __int64 a2)
{
    dest->Entry::Entry(source);
    return reinterpret_cast<__int64>(dest);
}

}   // namespace ns_bnet_Fingerprint_ctor_bnet_Fingerprint

// @f4 0x142648540
namespace ns_bnet_Fingerprint_operator_assign {
// A UTF-16 string with a small inline buffer: it uses its heap range when one is set, the inline buffer otherwise.
struct InlineWString {
    // copies the other string: starts empty on the inline buffer, then appends its characters

    unsigned __int64 Capacity() const { unsigned __int64 uiCap = pEnd - pBegin; return uiCap; }
    bool IsHeap() const { return Capacity() > 0; }
    const unsigned short* Data() const
    {
        if (IsHeap()) {
            return pBegin;
        }
        return Buffer;
    }
    InlineWString(const InlineWString& arOther) : uiLength(0)
    {
        Buffer[0] = 0;
        pCurrent = pBegin;
        const unsigned __int64 uiCount = arOther.uiLength;
        bnet_impl_detail_FixedString_Append_45(arOther.Data(), uiCount);
    }
    void bnet_impl_detail_FixedString_Append_45(const unsigned short* apData, unsigned __int64 auiCount);

    unsigned short* pBegin;
    unsigned short* pCurrent;
    unsigned short* pEnd;
    unsigned __int64 uiLength;
    unsigned short Buffer[0x30];
};

struct bnet_Fingerprint_operator_assign_Owner {
    bnet_Fingerprint_operator_assign_Owner(const bnet_Fingerprint_operator_assign_Owner& arOther);

    void* pFirst;
    void* pSecond;
    void* pThird;
    bool bFlag;
    InlineWString Text;
};

// bnet_Fingerprint_operator_assign: the copy constructor of the owner.
bnet_Fingerprint_operator_assign_Owner::bnet_Fingerprint_operator_assign_Owner(const bnet_Fingerprint_operator_assign_Owner& arOther)
    : pSecond(0), pThird(0), bFlag(false), Text(arOther.Text)
{
}
}   // namespace ns_bnet_Fingerprint_operator_assign

// @f4 0x142648d00
namespace ns_bnet_Fingerprint_allocateBSTR {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize);

// Allocates a length-prefixed copy of a UTF-16 string: a byte count header, the characters and a terminator.
struct bnet_Fingerprint_allocateBSTR_Owner {
    wchar_t* bnet_Fingerprint_allocateBSTR(const wchar_t* apString);
};

wchar_t* bnet_Fingerprint_allocateBSTR_Owner::bnet_Fingerprint_allocateBSTR(const wchar_t* apString)
{
    const unsigned __int64 uiLength = wcslen(apString);
    unsigned short* pBlock = (unsigned short*)bnet_impl_Memory_s_allocator(uiLength * 2 + 6);
    const unsigned short uiBytes = (unsigned short)(uiLength * 2);
    pBlock[0] = uiBytes;
    pBlock[1] = uiBytes >> 8;
    for (unsigned __int64 i = 0; i < uiLength; ++i) {
        pBlock[2 + i] = apString[i];
    }
    pBlock[2 + uiLength] = 0;
    return (wchar_t*)(pBlock + 2);
}
}   // namespace ns_bnet_Fingerprint_allocateBSTR

// @f4 0x142648db0
namespace ns_bnet_Fingerprint_c_str {
struct WideTextBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    std::vector<wchar_t> heap;
    size_t length;
    wchar_t buffer[32];

    const wchar_t* GetText() const;
};

// src: PC_PDB_2019 0x142648db0
const wchar_t* WideTextBuffer::GetText() const
{
    if (heap.capacity() > 0)
        return &heap[0];
    return buffer;
}
}   // namespace ns_bnet_Fingerprint_c_str

// @f4 0x142648e70
namespace ns_bnet_Fingerprint_connectWMI {
struct GUID
{
    uint32_t data1;
    uint16_t data2;
    uint16_t data3;
    uint8_t data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& clsid, void* outer, unsigned long context,
                                                                 const GUID& iid, void** object);
extern "C" __declspec(dllimport) long __stdcall CoSetProxyBlanket(void* proxy, unsigned long authnService,
                                                                  unsigned long authzService, wchar_t* serverName,
                                                                  unsigned long authnLevel, unsigned long impLevel,
                                                                  void* authInfo, unsigned long capabilities);

struct IWbemServices;

struct IWbemLocator
{
    virtual long QueryInterface(const GUID& iid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long ConnectServer(wchar_t* networkResource, wchar_t* user, wchar_t* password, wchar_t* locale,
                               long securityFlags, wchar_t* authority, void* context, IWbemServices** services);
};

struct WmiQuery
{
    void* unk00;
    IWbemLocator* locator;
    IWbemServices* services;
};

extern const GUID CLSID_WbemLocator;
extern const GUID IID_IWbemLocator;
extern const wchar_t string_2874[];
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);

wchar_t* bnet_Fingerprint_allocateBSTR(WmiQuery* query, const wchar_t* text);

unsigned char bnet_Fingerprint_connectWMI(WmiQuery* query)
{
    if (CoCreateInstance(CLSID_WbemLocator, 0, 1, IID_IWbemLocator, (void**)&query->locator) < 0 || !query->locator)
        return false;

    wchar_t* path = bnet_Fingerprint_allocateBSTR(query, string_2874);
    long result = query->locator->ConnectServer(path, 0, 0, 0, 0, 0, 0, &query->services);
    bnet_impl_detail_ToValue_ctor_helper_address(path - 2);
    if (result < 0 || !query->services)
        return false;

    return CoSetProxyBlanket(query->services, 10, 0, 0, 3, 3, 0, 0) >= 0;
}
}   // namespace ns_bnet_Fingerprint_connectWMI

// @f4 0x142648fb0
namespace ns_bnet_Fingerprint_getWMIQueryResultDataStartAndSize {
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const wchar_t* apString);

struct VariantValue
{
    uint16_t vt;
    uint16_t reserved[3];
    union
    {
        int32_t lVal;
        wchar_t* bstrVal;
    };
};

struct VariantReader
{
    bool bnet_Fingerprint_getWMIQueryResultDataStartAndSize(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const;
};

bool VariantReader::bnet_Fingerprint_getWMIQueryResultDataStartAndSize(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const
{
    switch (arValue.vt)
    {
    case 0:
    case 1:
        return false;
    case 3:
        arpData = &arValue.lVal;
        arSize = 4;
        return true;
    case 8:
        arpData = arValue.bstrVal;
        arSize = lstrlenW(arValue.bstrVal) * 2;
        return true;
    }
    return false;
}
}   // namespace ns_bnet_Fingerprint_getWMIQueryResultDataStartAndSize

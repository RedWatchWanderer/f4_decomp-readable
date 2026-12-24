// Functions of gamebryo/corelibs/nimain/NiString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"

// @f4 0x142974410
namespace ns_NiString_FromBool {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

char* NiString_Allocate(uint64_t size);

struct BoolString
{
    BoolString* NiString_FromBool(bool value);

    char* data;
};

BoolString* BoolString::NiString_FromBool(bool value)
{
    if (value)
    {
        char* p = NiString_Allocate(4);
        if (p)
        {
            memcpy_s(p, 5, "TRUE", 5);
            *(uint64_t*)(p - 8) = 4;
        }
        data = p;
        if (p)
            *(uint64_t*)(p - 8) = strlen(p);
        return this;
    }
    char* p = NiString_Allocate(5);
    if (p)
    {
        memcpy_s(p, 6, "FALSE", 6);
        *(uint64_t*)(p - 8) = 5;
    }
    data = p;
    if (p)
        *(uint64_t*)(p - 8) = strlen(p);
    return this;
}
}   // namespace ns_NiString_FromBool

// @f4 0x1429744f0
namespace ns_NiString_FromFloat {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class NiString
{
public:
    static NiString FromFloat(float f);
    NiString(const char* pcString);
    void Replace(const char* pcOld, const char* pcNew);

protected:
    static char* Allocate(size_t stLen);

public:
    char* m_kHandle;
};

NiString::NiString(const char* pcString)
{
    size_t len = strlen(pcString);
    char* handle = Allocate(len);
    if (handle)
    {
        memcpy_s(handle, len + 1, pcString, len + 1);
        ((size_t*)handle)[-1] = len;
    }
    m_kHandle = handle;
    if (m_kHandle)
        ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
}

// src: PC_PDB_2019 0x1429744f0
NiString NiString::FromFloat(float f)
{
    char acString[50];
    FormatTextBuffer(acString, 50, "%f", (double)f);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
}   // namespace ns_NiString_FromFloat

// @f4 0x142974670
namespace ns_NiString_FromPoint3 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
char* NiString_Allocate(size_t length);

// The characters of a counted string are preceded by this header.
struct CountedStringHeader {
    size_t length;
};

struct CountedString {
    CountedString(const char* source) : text(Copy(source))
    {
        if (text) {
            Header(text)->length = Length(text);
        }
    }

    static CountedStringHeader* Header(char* characters) { return reinterpret_cast<CountedStringHeader*>(characters) - 1; }

    static size_t Length(const char* characters) { return strlen(characters); }

    static char* Copy(const char* source)
    {
        size_t length = Length(source);
        char* copy = NiString_Allocate(length);
        if (copy) {
            memcpy_s(copy, length + 1, source, length + 1);
            Header(copy)->length = length;
        }
        return copy;
    }

    char* text;
};

// Formats the vector as text and returns it as a counted string.
CountedString NiString_FromPoint3(const NiPoint3& vector)
{
    char buffer[0x80];
    FormatTextBuffer(buffer, 0x80, "(%f, %f, %f)", vector.x, vector.y, vector.z);
    return CountedString(buffer);
}
}   // namespace ns_NiString_FromPoint3

// @f4 0x142974740
namespace ns_NiString_FromRGB {
// NiString_FromRGB: makes a text string of a colour, "#RGB(r, g, b)" with the three channels printed by
// FormatTextBuffer (bound by name in the symbol map) into a 128-byte buffer. The string keeps its length in a header
// just before its characters: the buffer is copied into a block of the text's length (NiString_Allocate) whose header
// gets the length, and the string's constructor then counts the length again. The string and the colour are private
// stand-ins in own words, structured after the Gamebryo 2.6 SDK's string class.

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

struct RGBColor
{
    float r;
    float g;
    float b;
};

char* NiString_Allocate(size_t length);   // a string block for the given length

class TextString
{
public:
    // The header before the characters.
    struct Header
    {
        size_t length;
    };

    TextString(const char* text)
    {
        handle = MakeHandle(text);
        UpdateLength();
    }

    static Header* GetHeader(char* characters) { return reinterpret_cast<Header*>(characters) - 1; }
    Header* GetHeader() const { return GetHeader(handle); }

    // A new block holding a copy of the text, its length in the header.
    static char* MakeHandle(const char* text)
    {
        size_t length = strlen(text);
        char* characters = NiString_Allocate(length);
        if (characters)
        {
            memcpy_s(characters, length + 1, text, length + 1);
            GetHeader(characters)->length = length;
        }
        return characters;
    }

    void UpdateLength()
    {
        if (handle)
            GetHeader()->length = strlen(handle);
    }

    static TextString NiString_FromRGB(RGBColor& color);

    char* handle;
};

TextString TextString::NiString_FromRGB(RGBColor& color)
{
    char text[128];
    FormatTextBuffer(text, 128, "#RGB(%f, %f, %f)", color.r, color.g, color.b);
    TextString result(text);
    return result;
}
}   // namespace ns_NiString_FromRGB

// @f4 0x142974810
namespace ns_NiString_FromRGBA {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiString
{
public:
    static NiString FromRGBA(NiColorA& kColor);
    NiString(const char* pcString);

protected:
    static char* Allocate(size_t stLen);

public:
    char* m_kHandle;
};

NiString::NiString(const char* pcString)
{
    size_t len = strlen(pcString);
    char* handle = Allocate(len);
    if (handle)
    {
        memcpy_s(handle, len + 1, pcString, len + 1);
        ((size_t*)handle)[-1] = len;
    }
    m_kHandle = handle;
    if (m_kHandle)
        ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
}

// src: PC_PDB_2019 0x142974810
NiString NiString::FromRGBA(NiColorA& kColor)
{
    char acString[160];
    FormatTextBuffer(acString, 160, "#RGBA(%f, %f, %f, %f)", (double)kColor.r, (double)kColor.g, (double)kColor.b, (double)kColor.a);
    return NiString(acString);
}
}   // namespace ns_NiString_FromRGBA

// @f4 0x142974900
namespace ns_NiString_operator_assign_NiString {
struct Holder {
    void* value;
};
void NiString_SetBuffer(Holder* holder, Holder* other);

// Assigns from the other holder unless both already hold the same value.
Holder* NiString_operator_assign_NiString(Holder* holder, Holder* other)
{
    if (other->value != holder->value) {
        NiString_SetBuffer(holder, other);
    }
    return holder;
}
}   // namespace ns_NiString_operator_assign_NiString

// @f4 0x142974930
namespace ns_NiString_operator_assign_NiString_2 {
// src: PC_PDB_2019 0x142974930
// NiString::operator=(char*) (Gamebryo/CoreLibs/NiMain/NiString.cpp): releases the current string body and replaces it
// with a fresh reference-counted copy of the given C string.

void NiFree(void* pvMem);

// src: PC_PDB_2019 (NiString: a handle to a reference-counted body; the header in front of the characters holds the
// buffer size, the reference count and the length)
class NiString
{
public:
    typedef char* StringHandle;

    NiString& operator=(char* lpsz);

protected:
    static StringHandle Allocate(size_t stStrLength);

    static void* GetRealBufferStart(const StringHandle& kHandle) { return (size_t*)kHandle - 3; }
    static void IncRefCount(StringHandle& kHandle);
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        size_t* pkMem = (size_t*)GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pkMem[1]);
        if (pkMem[1] == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void SetLength(StringHandle& kHandle, size_t stLength) { ((size_t*)kHandle)[-1] = stLength; }

    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }

    static __forceinline StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLen = strlen(pcStr);
        StringHandle kHandle = Allocate(stLen);
        if (kHandle == 0)
            return 0;
        memcpy_s(kHandle, stLen + 1, pcStr, stLen + 1);
        SetLength(kHandle, stLen);
        return kHandle;
    }

    void CalcLength()
    {
        if (m_kHandle)
            SetLength(m_kHandle, strlen(m_kHandle));
    }

    StringHandle m_kHandle;   // 00
};

NiString& NiString::operator=(char* lpsz)
{
    if (lpsz == m_kHandle)
        return *this;

    DecRefCount(m_kHandle);
    m_kHandle = AllocateAndCopy(lpsz);
    CalcLength();
    return *this;
}
}   // namespace ns_NiString_operator_assign_NiString_2

// @f4 0x142974a10
namespace ns_NiString_operator_assign_NiString_3 {
// src: PC_PDB_2019 0x142974a10
// NiString::operator=(char*) (Gamebryo/CoreLibs/NiMain/NiString.cpp): releases the current string body and replaces it
// with a fresh reference-counted copy of the given C string.

void NiFree(void* pvMem);

// src: PC_PDB_2019 (NiString: a handle to a reference-counted body; the header in front of the characters holds the
// buffer size, the reference count and the length)
class NiString
{
public:
    typedef char* StringHandle;

    NiString& NiString_operator_assign_char(char* lpsz);

protected:
    static StringHandle Allocate(size_t stStrLength);

    static void* GetRealBufferStart(const StringHandle& kHandle) { return (size_t*)kHandle - 3; }
    static void IncRefCount(StringHandle& kHandle);
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        size_t* pkMem = (size_t*)GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pkMem[1]);
        if (pkMem[1] == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void SetLength(StringHandle& kHandle, size_t stLength) { ((size_t*)kHandle)[-1] = stLength; }

    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }

    static __forceinline StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLen = strlen(pcStr);
        StringHandle kHandle = Allocate(stLen);
        if (kHandle == 0)
            return 0;
        memcpy_s(kHandle, stLen + 1, pcStr, stLen + 1);
        SetLength(kHandle, stLen);
        return kHandle;
    }

    void CalcLength()
    {
        if (m_kHandle)
            SetLength(m_kHandle, strlen(m_kHandle));
    }

    StringHandle m_kHandle;   // 00
};

NiString& NiString::NiString_operator_assign_char(char* lpsz)
{
    if (lpsz == m_kHandle)
        return *this;

    DecRefCount(m_kHandle);
    m_kHandle = AllocateAndCopy(lpsz);
    CalcLength();
    return *this;
}
}   // namespace ns_NiString_operator_assign_NiString_3

// @f4 0x142974b80
namespace ns_NiString_operator_assign_NiString_4 {
// src: PC_PDB_2019 0x142974b80

void* NiMalloc(size_t stSize);
void NiFree(void* pvMem);

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        __int64 m_RefCount;
        size_t m_cchStringLength;
    };

    NiString& operator=(char ch);
    void Concatenate(char ch);

protected:
    bool Resize(unsigned int uiDelta);
    static char* AllocateAndCopyHandle(char* kHandle);

    static StringHeader* GetRealBufferStart(StringHandle kHandle) { return ((StringHeader*)kHandle) - 1; }
    static size_t GetRefCount(StringHandle kHandle) { return GetRealBufferStart(kHandle)->m_RefCount; }
    static size_t GetLength(StringHandle kHandle) { return kHandle ? GetRealBufferStart(kHandle)->m_cchStringLength : 0; }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        StringHeader* pString = GetRealBufferStart(kHandle);
        _InterlockedDecrement64(&pString->m_RefCount);
        if (pString->m_RefCount == 0)
            Deallocate(kHandle);
    }
    static StringHandle Allocate(size_t stStrLength)
    {
        size_t stBufferSize = 0x20;
        StringHeader* pString = (StringHeader*)NiMalloc(stBufferSize);
        StringHandle kHandle = (StringHandle)(pString + 1);
        pString->m_cbBufferSize = stBufferSize;
        pString->m_RefCount = 1;
        pString->m_cchStringLength = 0;
        return kHandle;
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }
    void CopyOnWrite()
    {
        if (m_kHandle && GetRefCount(m_kHandle) > 1)
        {
            StringHandle kHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kHandle);
            DecRefCount(kHandle);
        }
    }

    StringHandle m_kHandle;
};

NiString& NiString::operator=(char ch)
{
    if (m_kHandle)
    {
        DecRefCount(m_kHandle);
        m_kHandle = 0;
    }
    m_kHandle = Allocate(1);
    m_kHandle[0] = ch;
    m_kHandle[1] = '\0';
    CalcLength();
    return *this;
}
}   // namespace ns_NiString_operator_assign_NiString_4

// @f4 0x142974c30
namespace ns_NiString_operator_add_assign_NiString {
void NiString_Concatenate_NiString(void* result, void* value);

// Builds the result from the value the second argument points to.
void* NiString_operator_add_assign_NiString(void* result, void** source)
{
    NiString_Concatenate_NiString(result, *source);
    return result;
}
}   // namespace ns_NiString_operator_add_assign_NiString

// @f4 0x142974c50
namespace ns_NiString_operator_add_assign_NiString_2 {
void NiString_Concatenate_NiString_2(void* apThis);

void* NiString_operator_add_assign_NiString_2(void* apThis)
{
	NiString_Concatenate_NiString_2(apThis);
	return apThis;
}
}   // namespace ns_NiString_operator_add_assign_NiString_2

// @f4 0x142974c70
namespace ns_NiString_operator_add_assign_NiString_3 {
void NiString_Concatenate_NiString(void* apThis);

void* NiString_operator_add_assign_NiString_3(void* apThis)
{
	NiString_Concatenate_NiString(apThis);
	return apThis;
}
}   // namespace ns_NiString_operator_add_assign_NiString_3

// @f4 0x142974c90
namespace ns_NiString_operator_add_assign_NiString_4 {
void NiString_Concatenate_NiString(void* apThis);

void* NiString_operator_add_assign_NiString_4(void* apThis)
{
	NiString_Concatenate_NiString(apThis);
	return apThis;
}
}   // namespace ns_NiString_operator_add_assign_NiString_4

// @f4 0x142974cb0
namespace ns_NiString_operator_add_assign_BSFixedString {
void* BSFixedString_QString(void*);
void NiString_Concatenate_NiString(void*, void*);

void* NiString_operator_add_assign_BSFixedString(void* object, void* object2)
{
    NiString_Concatenate_NiString(object, BSFixedString_QString(object2));
    return object;
}
}   // namespace ns_NiString_operator_add_assign_BSFixedString

// @f4 0x142974ce0
namespace ns_operator_add_NiString_NiString {
// Assigns a C string to a fixed string, taking a reference on its block.
// src: reasoned name (0x1429735b0, BSFixedString::Assign)
extern "C" void NiString_Concatenate_NiString(void* self, const char* text);

// The header a string block keeps in front of its characters: the reference
// count and the cached length.  src: Fallout 3 / New Vegas twin
struct StringBlock
{
    volatile __int64 refCount;   // 0x00
    __int64 length;              // 0x08
};

// A reference-counted, copy-on-write string.  src: Fallout 3 / New Vegas twin
// (BSFixedString: the characters sit just past a StringBlock header)
struct BSFixedString
{
    const char* data;   // 0x00

    BSFixedString(const BSFixedString& other) : data(other.data)
    {
        if (this->data != NULL) {
            StringBlock* block = reinterpret_cast<StringBlock*>(
                const_cast<char*>(this->data)) - 1;
            _InterlockedIncrement64(&block->refCount);
        }
    }
};

// The source of a line's lookup name.  src: reasoned name
struct NameSource
{
    const char* text;   // 0x00
};

// A chat line: its text and the string table it belongs to.
// src: reasoned name
struct ChatLine
{
    BSFixedString text;   // 0x00

    ChatLine(const BSFixedString& text, const NameSource* source);
};

// src: reasoned name
ChatLine::ChatLine(const BSFixedString& text, const NameSource* source)
    : text(text)
{
    NiString_Concatenate_NiString(&this->text, source->text);
}
}   // namespace ns_operator_add_NiString_NiString

// @f4 0x142974d10
namespace ns_operator_add_NiString {
struct SharedName;
void NiString_Concatenate_NiString_2(SharedName* name, bool flag);

// A pointer to a shared string whose 64-bit count sits 0x10 bytes before the text.
struct SharedName {
    SharedName(const SharedName& other, bool flag);

    char* text;
};

SharedName::SharedName(const SharedName& other, bool flag) : text(other.text) {
    if (text) {
        _InterlockedIncrement64(reinterpret_cast<__int64*>(text - 0x10));
    }
    NiString_Concatenate_NiString_2(this, flag);
}
}   // namespace ns_operator_add_NiString

// @f4 0x142974d50
namespace ns_operator_add_NiString_2 {
struct StringBufferHeader
{
    size_t allocationSize;
    size_t references;
    size_t length;
};

void* NiMalloc_u_int64(size_t bytes);

struct SharedString
{
    char* characters;

    void UpdateLength()
    {
        char* text = characters;
        if (text)
        {
            const size_t length = strlen(text);
            (reinterpret_cast<StringBufferHeader*>(text) - 1)->length = length;
        }
    }

    SharedString* operator_add_char_NiString(char first, const SharedString& suffix);
};

void NiString_Concatenate_NiString(SharedString* destination, const char* suffix);

SharedString* SharedString::operator_add_char_NiString(char first, const SharedString& suffix)
{
    const size_t initialAllocationSize = 32;
    StringBufferHeader* buffer = static_cast<StringBufferHeader*>(NiMalloc_u_int64(initialAllocationSize));
    buffer->allocationSize = initialAllocationSize;
    buffer->references = 1;
    buffer->length = 0;
    char* text = reinterpret_cast<char*>(buffer + 1);
    characters = text;
    text[0] = first;
    text[1] = '\0';
    UpdateLength();
    NiString_Concatenate_NiString(this, suffix.characters);
    return this;
}
}   // namespace ns_operator_add_NiString_2

// @f4 0x142974de0
namespace ns_operator_add_NiString_3 {
void NiString_Concatenate_NiString(uint64_t, uint64_t);

int64_t * operator_add_NiString_char(int64_t *argument1,int64_t *argument2,uint64_t argument3)

{
  int64_t value1;

  value1 = *argument2;
  *argument1 = value1;
  if (value1 != 0) {
    _InterlockedIncrement64((__int64 *)(value1 + -0x10));
  }
  NiString_Concatenate_NiString((uint64_t)(argument1),(uint64_t)(argument3));
  return argument1;
}
}   // namespace ns_operator_add_NiString_3

// @f4 0x142974e10
namespace ns_operator_add_NiString_BSFixedString {
struct Holder {
    char* data;
};
const char* BSFixedString_QString(void* name);
void NiString_Concatenate_NiString(void* result, void* value);

// Shares the other's buffer (reference count 16 bytes before it), then runs NiString_Concatenate_NiString with the name's text.
Holder* operator_add_NiString_BSFixedString(Holder* holder, const Holder* other, void* name)
{
    char* data = other->data;
    holder->data = data;
    if (data) {
        _InterlockedIncrement64(reinterpret_cast<long long*>(data - 0x10));
    }
    NiString_Concatenate_NiString(holder, const_cast<char*>(BSFixedString_QString(name)));
    return holder;
}
}   // namespace ns_operator_add_NiString_BSFixedString

// @f4 0x142974ea0
namespace ns_operator_add_BSFixedString_NiString {
extern uint64_t BSFixedString_QString(uint64_t);
extern void NiString_Concatenate_NiString(uint64_t, uint64_t);
extern uint64_t NiString_AllocateAndCopy(uint64_t);

int64_t * operator_add_BSFixedString_NiString(int64_t *argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;
  int64_t value2;
  int64_t value3;

  value1 = BSFixedString_QString(argument2);
  value2 = NiString_AllocateAndCopy(value1);
  *argument1 = value2;
  if (value2 != 0) {
    value3 = strlen((char *)value2);
    *(int64_t *)(value2 + -8) = value3;
  }
  NiString_Concatenate_NiString((uint64_t)argument1, *argument3);
  return argument1;
}
}   // namespace ns_operator_add_BSFixedString_NiString

// @f4 0x142974f00
namespace ns_NiString_MakeExternalCopy {
extern "C" void* NiMalloc_u_int64(size_t);
class NiString
{
public:
    char* MakeExternalCopy();
private:
    char* m_kHandle;
};
// src: PC_PDB_2019 0x142974f00
char* NiString::MakeExternalCopy()
{
    char* handle = m_kHandle;
    size_t length = handle == 0 ? 0 : *(size_t*)(handle - 8);
    unsigned int size = (unsigned int)length + 1;
    char* copy = (char*)NiMalloc_u_int64(size);
    char** slot = &m_kHandle;
    strcpy_s(copy, size, *slot);
    return copy;
}
}   // namespace ns_NiString_MakeExternalCopy

// @f4 0x142974f60
namespace ns_NiString_Allocate {
// src: RTTI / symbols in the executable
extern "C" void* NiMalloc_u_int64(size_t bytes);

char* NiString_Allocate(uint64_t stStrLength)
{
    uint64_t one = 1;
    uint64_t len = stStrLength;
    if (len == 0)
        len = one;
    uint64_t total = (uint32_t)(len + 0x19);
    uint64_t cap;
    if (total < 0x20)
        cap = 0x20;
    else if (total < 0x40)
        cap = 0x40;
    else if (total < 0x80)
        cap = 0x80;
    else if (total < 0xff)
        cap = 0xff;
    else if (total < 0x200)
        cap = 0x200;
    else if (total < 0x400)
        cap = 0x400;
    else
        cap = total + 1;
    char* p = (char*)NiMalloc_u_int64(cap);
    *(uint64_t*)p = cap;
    *(uint64_t*)(p + 8) = one;
    *(uint64_t*)(p + 0x10) = 0;
    return p + 0x18;
}
}   // namespace ns_NiString_Allocate

// @f4 0x142974ff0
namespace ns_NiString_AllocateAndCopy {
void* NiString_Allocate(size_t size);

void* NiString_AllocateAndCopy(const char* str)
{
    if (str == 0)
        return 0;

    size_t len = strlen(str);

    char* buffer = (char*)NiString_Allocate(len);
    if (buffer == 0)
        return 0;

    memcpy_s(buffer, len + 1, str, len + 1);
    *(size_t*)(buffer - 8) = len;
    return buffer;
}
}   // namespace ns_NiString_AllocateAndCopy

// @f4 0x142975070
namespace ns_NiString_AllocateAndCopyHandle {
uint64_t NiMalloc_u_int64(uint64_t);

uint64_t NiString_AllocateAndCopyHandle(uint64_t arg1)
{
    if (!(arg1 != 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 - 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 - 0x8);
    const uint64_t callResult1 = NiMalloc_u_int64(value1);
    *reinterpret_cast<uint64_t*>(callResult1) = value1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value2;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(callResult1 + 0x18), static_cast<size_t>(value2 + 0x1), reinterpret_cast<const void*>(arg1), static_cast<size_t>(value2 + 0x1)));
    return callResult1 + 0x18;
}
}   // namespace ns_NiString_AllocateAndCopyHandle

// @f4 0x1429750e0
namespace ns_NiString_Deallocate {
struct Holder {
    char* data;
};
void NiFree_void(void* block);

// Frees the held block (it starts 0x18 bytes before the data), if any, and clears the holder.
void NiString_Deallocate(Holder* holder)
{
    if (holder->data) {
        NiFree_void(holder->data - 0x18);
        holder->data = 0;
    }
}
}   // namespace ns_NiString_Deallocate

// @f4 0x142975130
namespace ns_NiString_DecRefCount {
struct Holder {
    char* text;
};
void NiFree_void(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void NiString_DecRefCount(Holder* holder)
{
    char* text = holder->text;
    if (text) {
        _InterlockedDecrement64(reinterpret_cast<long long*>(text - 0x10));
        if (*reinterpret_cast<long long*>(text - 0x10) == 0) {
            if (holder->text) {
                NiFree_void(holder->text - 0x18);
                holder->text = 0;
            }
        }
        holder->text = 0;
    }
}
}   // namespace ns_NiString_DecRefCount

// @f4 0x1429752d0
namespace ns_NiString_Resize {
void NiFree(void* apMem);

class NiString
{
protected:
    static char* Allocate(size_t auiStrLength);

    static size_t GetRealBufferSize(char* apHandle)
    {
        if (apHandle == 0)
            return 0;
        return *reinterpret_cast<size_t*>(apHandle - 0x18) - 0x18;
    }

    static size_t GetLength(const char* apHandle)
    {
        if (apHandle == 0)
            return 0;
        return *reinterpret_cast<const size_t*>(apHandle - 8);
    }

    static __int64* GetRefCountPtr(char* apHandle)
    {
        return reinterpret_cast<__int64*>(apHandle - 0x10);
    }

    void Deallocate(char*& arpHandle)
    {
        if (arpHandle)
        {
            NiFree(arpHandle - 0x18);
            arpHandle = 0;
        }
    }

    void DecRefCount(char*& arpHandle)
    {
        if (arpHandle)
        {
            __int64* pRefCount = GetRefCountPtr(arpHandle);
            _InterlockedDecrement64(pRefCount);
            if (*pRefCount == 0)
            {
                Deallocate(arpHandle);
            }
            arpHandle = 0;
        }
    }

    void CalcLength()
    {
        if (m_kHandle)
        {
            *reinterpret_cast<size_t*>(m_kHandle - 8) = strlen(m_kHandle);
        }
    }

    bool Resize(unsigned int uiDelta);

private:
    char* m_kHandle;
};

// src: PC_PDB_2019 0x1429752d0
bool NiString::Resize(unsigned int uiDelta)
{
    size_t stNewSize = static_cast<unsigned int>(GetLength(m_kHandle)) + uiDelta;
    if (stNewSize + 1 > GetRealBufferSize(m_kHandle))
    {
        char* pcNewHandle = Allocate(stNewSize);
        unsigned int uiCopyLen = static_cast<unsigned int>(GetLength(m_kHandle));
        memcpy_s(pcNewHandle, stNewSize, m_kHandle, static_cast<unsigned int>(GetLength(m_kHandle)));
        pcNewHandle[uiCopyLen] = '\0';
        DecRefCount(m_kHandle);
        m_kHandle = pcNewHandle;
        CalcLength();
        return true;
    }
    return false;
}
}   // namespace ns_NiString_Resize

// @f4 0x1429753d0
namespace ns_NiString_SetBuffer {
// Frees an allocation through the engine allocator.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void NiFree_void(void* pBlock);

// The header in front of a reference-counted payload: the payload starts at
// +0x18 and the shared 64-bit count sits at +0x08.  src: reasoned name
struct RefCountHeader
{
    uint32_t m_uiPad00;              // +0x00
    uint32_t m_uiPad04;
    long long m_iRefCount;           // +0x08
    uint64_t m_uiPad10;              // +0x10
};

// Assigns one reference-counted pointer to another.  src: reasoned name
void NiString_SetBuffer(void** ppDst, void** ppSrc)
{
    void* pOld = *ppDst;
    if (*ppSrc == pOld)
        return;

    if (pOld != 0)
    {
        RefCountHeader* pOldHeader = (RefCountHeader*)((char*)pOld - 0x18);
        _InterlockedDecrement64(&pOldHeader->m_iRefCount);
        if (pOldHeader->m_iRefCount == 0)
        {
            if (*ppDst != 0)
            {
                NiFree_void((char*)*ppDst - 0x18);
                *ppDst = 0;
            }
        }
        *ppDst = 0;
    }

    if (*ppSrc != 0)
    {
        RefCountHeader* pNewHeader = (RefCountHeader*)((char*)*ppSrc - 0x18);
        _InterlockedIncrement64(&pNewHeader->m_iRefCount);
    }

    *ppDst = *ppSrc;
}
}   // namespace ns_NiString_SetBuffer

// @f4 0x142975470
namespace ns_NiString_CopyOnWrite {
void NiFree(void* p);

struct Header
{
    uint64_t capacity;              // 0x00
    unsigned long long refCount;    // 0x08
    uint64_t length;                // 0x10
};

class NiString
{
protected:
    void CopyOnWrite(bool bForceCopy);
    static char* AllocateAndCopyHandle(char* pcHandle);

public:
    char* m_kHandle;
};

// src: PC_PDB_2019 0x142975470
void NiString::CopyOnWrite(bool bForceCopy)
{
    char* old = m_kHandle;
    if ((old && ((Header*)(old - 0x18))->refCount > 1) || bForceCopy)
    {
        m_kHandle = AllocateAndCopyHandle(old);
        if (old)
        {
            Header* header = (Header*)(old - 0x18);
            _InterlockedDecrement64((long long*)&header->refCount);
            if (header->refCount == 0)
                NiFree(header);
        }
    }
}
}   // namespace ns_NiString_CopyOnWrite

// @f4 0x1429754d0
namespace ns_NiString_CopyOnWriteAndResize {
// NiString::CopyOnWriteAndResize  // src: PDB 1.10.155

void NiFree(void* pvMemory);

struct NiStringHandle
{
    void* m_pvUnk00;
    uint64_t m_uiRefCount;
    uint64_t m_uiUnk10;
    char m_acString[1];
};

class NiString
{
public:
    void CopyOnWriteAndResize(unsigned int uiSize, bool bForceCopy);

protected:
    bool Resize(unsigned int uiSize);
    static char* AllocateAndCopyHandle(char* pcData);

    char* m_pcData;
};

void NiString::CopyOnWriteAndResize(unsigned int uiSize, bool bForceCopy)
{
    if (Resize(uiSize))
        return;

    char* pcOld = m_pcData;
    if ((pcOld && reinterpret_cast<NiStringHandle*>(pcOld - 0x18)->m_uiRefCount > 1) || bForceCopy)
    {
        m_pcData = AllocateAndCopyHandle(pcOld);
        if (pcOld)
        {
            NiStringHandle* pkOld = reinterpret_cast<NiStringHandle*>(pcOld - 0x18);
            _InterlockedDecrement64(reinterpret_cast<__int64*>(&pkOld->m_uiRefCount));
            if (pkOld->m_uiRefCount == 0)
                NiFree(pkOld);
        }
    }
}
}   // namespace ns_NiString_CopyOnWriteAndResize

// @f4 0x142975590
namespace ns_NiString_vformat {
// src: PC_PDB_2019 0x142975590
// NiString owns a handle to a buffer with a 24-byte header before the characters.
struct NiString
{
    char* m_kHandle;  // src: PDB 1.10.155

    char* vformat(const char* fmt, char* argPtr);  // src: PC_PDB_2019 0x142975590
};

extern "C" __declspec(dllimport) int _vsnprintf_s(char* buffer, size_t bufferSize, size_t count, const char* format, char* argPtr);
extern "C" void* NiMalloc_u_int64(size_t size);
extern "C" void NiFree_void(void* ptr);

char* NiString::vformat(const char* fmt, char* argPtr)  // src: PC_PDB_2019 0x142975590
{
    char* handle = m_kHandle;
    size_t capacity;
    if (handle == nullptr)
        capacity = 0;
    else
        capacity = *(size_t*)(handle - 0x18) - 0x18;

    int written = -1;
    if (capacity != 0)
        _vsnprintf_s(handle, capacity, capacity - 1, fmt, argPtr);

    while (true)
    {
        if (written >= 0)
        {
            if (handle == nullptr)
                goto allocate;
            if ((unsigned int)written != capacity - 1)
                break;
        }
        if (handle != nullptr)
            NiFree_void(handle - 0x18);

    allocate:
        size_t doubled = capacity + capacity;
        if (doubled == 0)
            doubled = 1;
        size_t wanted = (unsigned int)(doubled + 25);
        size_t allocSize;
        if (wanted < 0x20)
            allocSize = 0x20;
        else if (wanted < 0x40)
            allocSize = 0x40;
        else if (wanted < 0x80)
            allocSize = 0x80;
        else if (wanted < 0xff)
            allocSize = 0xff;
        else if (wanted < 0x200)
            allocSize = 0x200;
        else if (wanted < 0x400)
            allocSize = 0x400;
        else
            allocSize = wanted + 1;

        void* memory = NiMalloc_u_int64(allocSize);
        *(size_t*)memory = allocSize;
        handle = (char*)memory + 0x18;
        *(size_t*)((char*)memory + 8) = 1;
        *(size_t*)((char*)memory + 0x10) = 0;

        if (handle == nullptr)
            capacity = 0;
        else
            capacity = *(size_t*)(handle - 0x18) - 0x18;

        written = _vsnprintf_s(handle, capacity, capacity - 1, fmt, argPtr);
    }

    handle[written] = '\0';
    *(long long*)(handle - 8) = written;
    return handle;
}
}   // namespace ns_NiString_vformat

// @f4 0x1429757c0
namespace ns_operator_eq_NiString_BSFixedString {
struct BSFixedString_1429757c0 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_1429757c0* s);

struct NiString_1429757c0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x1429757c0
bool CompareNiFixed(const NiString_1429757c0& a, const BSFixedString_1429757c0& b) {
    return a.Compare(BSFixedString_QString(&b)) == 0;
}
}   // namespace ns_operator_eq_NiString_BSFixedString

// @f4 0x142975970
namespace ns_operator_ne_NiString_BSFixedString {
struct BSFixedString_142975970 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142975970* s);

struct NiString_142975970 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975970
bool CompareNiFixed(const NiString_142975970& a, const BSFixedString_142975970& b) {
    return a.Compare(BSFixedString_QString(&b)) != 0;
}
}   // namespace ns_operator_ne_NiString_BSFixedString

// @f4 0x142975a60
namespace ns_operator_ne_BSFixedString_NiString {
struct BSFixedString_142975a60 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142975a60* s);

struct NiString_142975a60 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975a60
bool CompareFixedNi(const BSFixedString_142975a60& a, const NiString_142975a60& b) {
    return b.Compare(BSFixedString_QString(&a)) != 0;
}
}   // namespace ns_operator_ne_BSFixedString_NiString

// @f4 0x142975bb0
namespace ns_operator_lt_NiString_BSFixedString {
struct BSFixedString_142975bb0 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142975bb0* s);

struct NiString_142975bb0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975bb0
bool CompareNiFixed(const NiString_142975bb0& a, const BSFixedString_142975bb0& b) {
    return a.Compare(BSFixedString_QString(&b)) < 0;
}
}   // namespace ns_operator_lt_NiString_BSFixedString

// @f4 0x142975ca0
namespace ns_operator_lt_BSFixedString_NiString {
struct BSFixedString_142975ca0 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142975ca0* s);

struct NiString_142975ca0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975ca0
bool CompareFixedNi(const BSFixedString_142975ca0& a, const NiString_142975ca0& b) {
    return b.Compare(BSFixedString_QString(&a)) > 0;
}
}   // namespace ns_operator_lt_BSFixedString_NiString

// @f4 0x142975df0
namespace ns_operator_gt_NiString_BSFixedString {
struct NiString { const char* m_pcString; };
struct BSFixedString { const char* QString() const; };

bool operator_gt_NiString_BSFixedString(const NiString& s1, const BSFixedString& s2)
{
    int r;
    const char* p2 = s2.QString();
    if (!p2)
    {
        const char* p1 = s1.m_pcString;
        r = p1 ? *p1 : 0;
    }
    else
    {
        const char* p1 = s1.m_pcString;
        if (!p1) r = -*p2;
        else r = strcmp(p1, p2);
    }
    return r > 0;
}
}   // namespace ns_operator_gt_NiString_BSFixedString

// @f4 0x142975ee0
namespace ns_operator_gt_BSFixedString_NiString {
struct BSFixedString_142975ee0 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142975ee0* s);

struct NiString_142975ee0 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975ee0
bool CompareFixedNi(const BSFixedString_142975ee0& a, const NiString_142975ee0& b) {
    return b.Compare(BSFixedString_QString(&a)) < 0;
}
}   // namespace ns_operator_gt_BSFixedString_NiString

// @f4 0x142976030
namespace ns_operator_le_NiString_BSFixedString {
struct BSFixedString_142976030 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976030* s);

struct NiString_142976030 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976030
bool CompareNiFixed_142976030(const NiString_142976030& a, const BSFixedString_142976030& b) {
    return a.Compare(BSFixedString_QString(&b)) <= 0;
}
}   // namespace ns_operator_le_NiString_BSFixedString

// @f4 0x142976120
namespace ns_operator_le_BSFixedString_NiString {
struct BSFixedString_142976120 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976120* s);

struct NiString_142976120 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976120
bool CompareFixedNi_142976120(const BSFixedString_142976120& a, const NiString_142976120& b) {
    return b.Compare(BSFixedString_QString(&a)) >= 0;
}
}   // namespace ns_operator_le_BSFixedString_NiString

// @f4 0x142976270
namespace ns_operator_ge_NiString_BSFixedString {
// src: REASONED

// The fixed string is not in the shared headers; only the accessor this comparison calls is declared.
struct BSFixedString_142976270
{
    const char* data;  // 0x00
};

const char* BSFixedString_QString(const BSFixedString_142976270* fixedString);

struct Name_142976270
{
    bool operator_ge_NiString_BSFixedString(const BSFixedString_142976270& other) const;

    const char* text;  // 0x00
};

// Whether this name sorts at or after the other; either string may be null and sorts as empty.
bool Name_142976270::operator_ge_NiString_BSFixedString(const BSFixedString_142976270& other) const
{
    const char* b = BSFixedString_QString(&other);

    int result;
    if (b == 0)
    {
        if (text == 0)
            result = 0;
        else
            result = (int)(signed char)*text;
    }
    else if (text == 0)
    {
        result = -(int)(signed char)*b;
    }
    else
    {
        result = strcmp(text, b);
    }

    return result >= 0;
}
}   // namespace ns_operator_ge_NiString_BSFixedString

// @f4 0x142976360
namespace ns_operator_ge_BSFixedString_NiString {
struct BSFixedString_142976360 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976360* s);

struct NiString_142976360 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976360
bool CompareFixedNi_142976360(const BSFixedString_142976360& a, const NiString_142976360& b) {
    return b.Compare(BSFixedString_QString(&a)) <= 0;
}
}   // namespace ns_operator_ge_BSFixedString_NiString

// @f4 0x142976490
namespace ns_operator_eq_BSFixedString_NiString {
struct BSFixedString_142976490 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976490* s);

struct NiString_142976490 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976490
bool CompareFixedNi_142976490(const BSFixedString_142976490& a, const NiString_142976490& b) {
    return b.Compare(BSFixedString_QString(&a)) == 0;
}
}   // namespace ns_operator_eq_BSFixedString_NiString

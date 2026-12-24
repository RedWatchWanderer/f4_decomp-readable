// Functions of gamebryo/corelibs/nimain/NiString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x142972320
namespace ns_NiString_ctor_u_int64 {
struct Holder {
    char* text;
};
char* NiString_Allocate(void* source);

// Takes an empty text buffer from NiString_Allocate, storing its length in the header 8 bytes before it.
Holder* NiString_ctor_u_int64(Holder* holder, void* source)
{
    holder->text = NiString_Allocate(source);
    *holder->text = 0;
    char* text = holder->text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace ns_NiString_ctor_u_int64

// @f4 0x142972360
namespace ns_NiString_ctor_int {
struct Holder {
    char* text;
};
char* NiString_Allocate(void* source);

// Takes an empty text buffer of the size (none when negative) from NiString_Allocate, storing its length before it.
Holder* NiString_ctor_int(Holder* holder, int size)
{
    holder->text = NiString_Allocate(reinterpret_cast<void*>(static_cast<intptr_t>(size < 0 ? 0 : size)));
    *holder->text = 0;
    char* text = holder->text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace ns_NiString_ctor_int

// @f4 0x1429723b0
namespace ns_NiString_ctor_NiString {
struct CharacterStorage
{
    size_t allocationSize;
    size_t referenceCount;
    size_t length;
    char text[8];
};

struct OwnedText
{
    char* text;

    OwnedText* NiString_ctor_NiString(char character);

    void RefreshLength()
    {
        if (text)
        {
            size_t length = strlen(text);
            CharacterStorage* storage = reinterpret_cast<CharacterStorage*>(text - offsetof(CharacterStorage, text));
            storage->length = length;
        }
    }
};

void* NiMalloc_u_int64(size_t allocationSize);

OwnedText* OwnedText::NiString_ctor_NiString(char character)
{
    CharacterStorage* storage = static_cast<CharacterStorage*>(NiMalloc_u_int64(sizeof(CharacterStorage)));
    storage->allocationSize = sizeof(CharacterStorage);
    storage->referenceCount = 1;
    storage->length = 0;
    char* buffer = storage->text;
    text = buffer;
    buffer[0] = character;
    buffer[1] = '\0';
    RefreshLength();
    return this;
}
}   // namespace ns_NiString_ctor_NiString

// @f4 0x142972430
namespace ns_NiString_ctor_NiString_2 {
struct Holder {
    char* text;
};
char* NiString_AllocateAndCopy(void* source);

// Takes the text from NiString_AllocateAndCopy, storing its length in the header 8 bytes before it.
Holder* NiString_ctor_NiString_2(Holder* holder, void* source)
{
    char* text = NiString_AllocateAndCopy(source);
    holder->text = text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace ns_NiString_ctor_NiString_2

// @f4 0x142972490
namespace ns_NiString_ctor_BSFixedString {
extern void* BSFixedString_QString(void*);
extern char* NiString_AllocateAndCopy(void*);

struct StrHead {
    uint64_t len;
};

// Stand-in for the string owner (Q5 flagged until include/ has the class).
class Owner {
public:
    char* f00;            // +0x00

    Owner* NiString_ctor_BSFixedString(void* a2);
};

Owner* Owner::NiString_ctor_BSFixedString(void* a2)
{
    f00 = NiString_AllocateAndCopy(BSFixedString_QString(a2));
    if (f00) {
        size_t n = (size_t)-1;
        do {
            n++;
        } while (f00[n] != 0);
        ((StrHead*)f00)[-1].len = n;
    }
    return this;
}
}   // namespace ns_NiString_ctor_BSFixedString

// @f4 0x1429724e0
namespace ns_NiString_dtor {
struct Holder {
    char* text;
};
void NiFree_void(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void NiString_dtor(Holder* holder)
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
}   // namespace ns_NiString_dtor

// @f4 0x142972530
namespace ns_NiString_Length {
// Returns the count stored 8 bytes before the data, or 0 for no data.
uint32_t NiString_Length(char** holder)
{
    char* data = *holder;
    if (!data) {
        return 0;
    }
    return *reinterpret_cast<uint32_t*>(data - 8);
}
}   // namespace ns_NiString_Length

// @f4 0x142972550
namespace ns_NiString_IsEmpty {
struct StringHolder {
    uint64_t* data;
    bool NiString_IsEmpty() const;
};

bool StringHolder::NiString_IsEmpty() const
{
    uint64_t len = (data == nullptr ? 0 : data[-1]);
    return (uint32_t)len == 0;
}
}   // namespace ns_NiString_IsEmpty

// @f4 0x142972580
namespace ns_NiString_Empty {
struct Holder {
    char* text;
};
void NiFree_void(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void NiString_Empty(Holder* holder)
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
}   // namespace ns_NiString_Empty

// @f4 0x1429725f0
namespace ns_NiString_SetAt {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x1429725f0
void NiString::SetAt(unsigned int ui, char c)
{
    unsigned int uiLength = Length();
    if (ui < uiLength)
    {
        CopyOnWrite();
        m_kHandle[ui] = c;
        if (c == 0)
            SetLength(ui);
    }
}
}   // namespace ns_NiString_SetAt

// @f4 0x142972770
namespace ns_NiString_EqualsNoCase {
class NiString {
public:
    char* handle;
    unsigned int Length() const
    {
        size_t length = 0;
        if (handle)
            length = reinterpret_cast<const size_t*>(handle)[-1];
        return static_cast<unsigned int>(length);
    }
    int CompareNoCase(const char* text) const
    {
        if (!handle)
            return -*text;
        return _stricmp(handle, text);
    }
    bool EqualsNoCase(const char* text) const;
};

// src: PC_PDB_2019 0x142972770
bool NiString::EqualsNoCase(const char* text) const
{
    if (!text)
        return !handle;
    if (strlen(text) != Length())
        return false;
    return CompareNoCase(text) == 0;
}
}   // namespace ns_NiString_EqualsNoCase

// @f4 0x1429728f0
namespace ns_NiString_GetSubstring_u_int_char {
// src: PC_PDB_2019 0x1429728f0 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_strpbrk;
void NiString_GetSubstring_u_int_u_int(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint8_t* NiString_GetSubstring_u_int_char(uint8_t* self, uint8_t* a1, uint32_t a2, uint8_t* a3)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((a2 < *(uint32_t*)((uint8_t*)(uint8_t*)t0 - 0x8))) {
            if (((uint64_t)a3 != (uint64_t)0)) {
                r1 = ((uint64_t (*)(uint64_t, uint8_t*))imp_strpbrk)((t0 + (uint64_t)a2), a3);
                t2 = imp_strpbrk;
                if ((r1 == (uint64_t)0)) {
                    *(uint64_t*)(a1) = (uint64_t)0;
                    return a1;
                } else {
                    NiString_GetSubstring_u_int_u_int(self, a1, a2, ((uint32_t)r1 - *(uint32_t*)(self)));
                    return a1;
                }
            } else {
                *(uint64_t*)(a1) = (uint64_t)0;
                return a1;
            }
        } else {
            *(uint64_t*)(a1) = (uint64_t)0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        return a1;
    }
}
}   // namespace ns_NiString_GetSubstring_u_int_char

// @f4 0x142972990
namespace ns_NiString_Find_NiString {
// src: PC_PDB_2019 0x142972990

struct NiStringFind
{
    char* m_kHandle;
    unsigned int Find(char c, unsigned int uiStart) const;
};

unsigned int NiStringFind::Find(char c, unsigned int uiStart) const
{
    if (!m_kHandle || uiStart >= *(unsigned int*)(m_kHandle - 8))
        return 0xffffffff;
    const char* found = strchr(m_kHandle + uiStart, c);
    if (!found)
        return 0xffffffff;
    int offset = (int)(found - m_kHandle);
    return offset < 0 ? 0xffffffffu : (unsigned int)offset;
}
}   // namespace ns_NiString_Find_NiString

// @f4 0x1429729e0
namespace ns_NiString_Find_NiString_2 {
struct String {
    char* data;
};

int NiString_Find(String* self, const char* sub, uint32_t start)
{
    if (!self->data || start >= *(uint32_t*)(self->data - 8) || !sub || !*sub)
        return -1;
    char* found = strstr(self->data + start, sub);
    if (!found)
        return -1;
    int index = (int)(found - self->data);
    if (index < 0)
        index = -1;
    return index;
}
}   // namespace ns_NiString_Find_NiString_2

// @f4 0x142972a40
namespace ns_NiString_Contains {
class NiString {
public:
    char* handle;
    unsigned int Length() const
    {
        return handle ? static_cast<unsigned int>(reinterpret_cast<const size_t*>(handle)[-1]) : 0;
    }

    unsigned int Find(const char* text, unsigned int start = 0) const
    {
        if (!handle || start >= Length() || !text || !*text)
            return static_cast<unsigned int>(-1);
        const char* found = strstr(handle + start, text);
        if (!found)
            return static_cast<unsigned int>(-1);
        int offset = static_cast<int>(found - handle);
        return offset < 0 ? static_cast<unsigned int>(-1) : offset;
    }

    bool Contains(const char* text) const;
};

// src: PC_PDB_2019 0x142972a40
bool NiString::Contains(const char* text) const
{
    return Find(text) != static_cast<unsigned int>(-1);
}
}   // namespace ns_NiString_Contains

// @f4 0x142972aa0
namespace ns_NiString_ContainsNoCase {
// src: PC_PDB_2019 0x142972aa0
class NiString
{
public:
    unsigned int Length() const;
    bool ContainsNoCase(const char* pcStr) const;
    char* m_kHandle;
};

bool NiString::ContainsNoCase(const char* pcStr) const
{
    const char* pcHandle = m_kHandle;
    if (pcHandle == pcStr && pcStr != NULL)
        return true;
    if (pcStr == NULL || pcHandle == NULL)
        return false;
    size_t stLen = strlen(pcStr);
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        if (_strnicmp(&pcHandle[ui], pcStr, stLen) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_NiString_ContainsNoCase

// @f4 0x142972b70
namespace ns_NiString_FindReverse {
class NiString
{
public:
    char* m_kHandle;

    unsigned int FindReverse(char c) const;
};

// src: PC_PDB_2019 0x142972b70
unsigned int NiString::FindReverse(char c) const
{
    if (m_kHandle == nullptr)
        return 0xFFFFFFFFu;
    const char* found = strrchr(m_kHandle, c);
    if (found == nullptr)
        return 0xFFFFFFFFu;
    if (c == 0)
        return 0xFFFFFFFFu;
    int diff = static_cast<int>(found - m_kHandle);
    return diff < 0 ? 0xFFFFFFFFu : static_cast<unsigned int>(diff);
}
}   // namespace ns_NiString_FindReverse

// @f4 0x142972bd0
namespace ns_NiString_FindOneOf {
struct String
{
    int32_t NiString_FindOneOf(const char* characters, uint32_t start) const;

    char* text;
};

// Returns the index of the first character at or after start that is one of characters, or -1 when there is none.
int32_t String::NiString_FindOneOf(const char* characters, uint32_t start) const
{
    if (!characters || !*characters || !text)
        return -1;
    const char* found = strpbrk(text + start, characters);
    if (!found)
        return -1;
    int32_t index = (int32_t)(found - text);
    if (index < 0)
        index = -1;
    return index;
}
}   // namespace ns_NiString_FindOneOf

// @f4 0x142972c20
namespace ns_NiString_Mid {
void NiFree(void* pvMem) throw();
extern "C" char* NiString_Allocate(size_t stCount) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = NiString_Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    size_t Length() const
    {
        return m_kHandle == 0 ? 0 : GetLength(m_kHandle);
    }

    NiString Mid(unsigned int uiBegin, unsigned int uiCount) const throw();
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0) return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0) return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0) Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle) { NiFree(GetRealBufferStart(kHandle)); kHandle = 0; }
    }
    void CalcLength()
    {
        if (m_kHandle == 0) return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};


// src: PC_PDB_2019 0x142972c20
NiString NiString::Mid(unsigned int uiBegin, unsigned int uiCount) const throw()
{
    unsigned int uiEnd = uiBegin + uiCount;
    if (uiEnd > (unsigned int)Length() || uiCount == 0xffffffff)
        uiEnd = (unsigned int)Length();

    if (uiBegin < uiEnd && m_kHandle != 0 && uiBegin < (unsigned int)Length() && uiEnd <= (unsigned int)Length())
    {
        NiString kString(uiEnd - uiBegin + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiBegin) + 1, m_kHandle + uiBegin, uiEnd - uiBegin);
        kString.m_kHandle[uiEnd - uiBegin] = 0;
        kString.CalcLength();
        return kString;
    }
    return NiString();
}
}   // namespace ns_NiString_Mid

// @f4 0x142972f90
namespace ns_NiString_Replace {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    unsigned int Find(const char* pcString, unsigned int uiStart = 0) const
    {
        if (uiStart >= Length() || pcString[0] == '\0')
            return (unsigned int)-1;

        const char* pcFound = strstr(m_kHandle + uiStart, pcString);
        if (pcFound == 0)
            return (unsigned int)-1;

        int iIndex = (int)(pcFound - m_kHandle);
        if (iIndex < 0)
            return (unsigned int)-1;
        return iIndex;
    }
    void Replace(const char* pcWhatToReplace, const char* pcReplaceWith);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Replace: replaces every occurrence of pcWhatToReplace with pcReplaceWith.
// src: PC_PDB_2019 0x142972f90
void NiString::Replace(const char* pcWhatToReplace, const char* pcReplaceWith)
{
    if (pcWhatToReplace == 0 || pcReplaceWith == 0)
        return;

    unsigned int uiWhatLength = (unsigned int)strlen(pcWhatToReplace);
    unsigned int uiWithLength = (unsigned int)strlen(pcReplaceWith);
    unsigned int uiOccurrences = 0;
    unsigned int uiOrigLength = Length();
    unsigned int uiStart = 0;

    while (uiStart < uiOrigLength && uiStart != (unsigned int)-1)
    {
        uiStart = Find(pcWhatToReplace, uiStart);
        if (uiStart != (unsigned int)-1)
        {
            uiOccurrences++;
            uiStart += uiWhatLength;
        }
    }

    if (uiOccurrences > 0)
    {
        unsigned int uiNewLength = uiOrigLength + uiOccurrences * (uiWithLength - uiWhatLength);
        if (uiNewLength > uiOrigLength)
        {
            if (!Resize(uiNewLength - uiOrigLength))
                CopyOnWrite();
        }
        else
        {
            CopyOnWrite();
        }

        uiStart = 0;
        while (uiStart < uiNewLength && uiOccurrences > 0)
        {
            char* pcStart = strstr(m_kHandle + uiStart, pcWhatToReplace);
            char* pcEnd = pcStart + uiWhatLength;
            memmove(pcStart + uiWithLength, pcEnd, strlen(pcEnd) + 1);
            memcpy(pcStart, pcReplaceWith, uiWithLength);
            uiOccurrences--;
            uiStart = (unsigned int)(pcStart - m_kHandle) + uiWithLength;
        }

        CalcLength();
    }
}
}   // namespace ns_NiString_Replace

// @f4 0x142973170
namespace ns_NiString_Format {
void NiFree_void(void* p);
char* NiString_AllocateAndCopyHandle(char* handle);
struct NiString;
char* NiString_vformat(NiString* self, const char* fmt, char* args);

struct Header
{
    uint64_t capacity;              // 0x00
    long long refCount;    // 0x08
    uint64_t length;                // 0x10
};

inline void Dec(volatile long long* v) { _InterlockedDecrement64(v); }
inline void Inc(volatile long long* v) { _InterlockedIncrement64(v); }

struct NiString
{
    char* data;

    void Format(const char* fmt, ...);
};

void NiString::Format(const char* fmt, ...)
{
    char* old = data;
    if (old)
        Inc(&((Header*)(old - 0x18))->refCount);
    char* current = data;
    data = NiString_AllocateAndCopyHandle(current);
    if (current)
    {
        Header* header = (Header*)(current - 0x18);
        Dec(&header->refCount);
        if (header->refCount == 0)
            NiFree_void(header);
    }
    va_list args;
    va_start(args, fmt);
    data = NiString_vformat(this, fmt, args);
    va_end(args);
    if (old)
    {
        Header* header = (Header*)(old - 0x18);
        Dec(&header->refCount);
        if (header->refCount == 0)
            NiFree_void(header);
    }
}
}   // namespace ns_NiString_Format

// @f4 0x142973200
namespace ns_NiString_ToUpper {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const;

    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x142973200
void NiString::ToUpper()
{
    if (m_kHandle == 0)
        return;
    CopyOnWrite();
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        char c = m_kHandle[ui];
        if (c >= 'a' && c <= 'z')
            m_kHandle[ui] = c - 'a' + 'A';
    }
}
}   // namespace ns_NiString_ToUpper

// @f4 0x142973290
namespace ns_NiString_ToLower {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const;

    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x142973290
void NiString::ToLower()
{
    if (m_kHandle == 0)
        return;
    CopyOnWrite();
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        char c = m_kHandle[ui];
        if (c >= 'A' && c <= 'Z')
            m_kHandle[ui] = c - 'A' + 'a';
    }
}
}   // namespace ns_NiString_ToLower

// @f4 0x142973320
namespace ns_NiString_Reverse {
// src: PC_PDB_2019 0x141b3d920
void NiFree(void* mem);

class NiString
{
public:
    // src: reasoned name
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    // src: PC_PDB_2019 0x142972530
    unsigned int Length() const
    {
        return (unsigned int)GetLength(m_kHandle);
    }

    void Reverse();

protected:
    // src: reasoned name
    static StringHeader* GetHeader(char* handle)
    {
        return (StringHeader*)(handle - sizeof(StringHeader));
    }

    // src: reasoned name
    static size_t GetLength(char* handle)
    {
        if (handle == 0)
            return 0;
        else
            return GetHeader(handle)->m_cchStringLength;
    }

    // src: PC_PDB_2019 0x142975070
    static char* AllocateAndCopyHandle(char* handle);

    // src: reasoned name
    static void Deallocate(char* handle)
    {
        if (handle)
            NiFree(GetHeader(handle));
    }

    // src: reasoned name
    static void DecRefCount(char* handle)
    {
        if (handle == 0)
            return;
        StringHeader* header = GetHeader(handle);
        _InterlockedDecrement64((long long*)&header->m_RefCount);
        if (header->m_RefCount == 0)
            Deallocate(handle);
    }

    // src: PC_PDB_2019 0x142975470
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetHeader(m_kHandle)->m_RefCount > 1) || bForceCopy)
        {
            char* oldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(oldHandle);
            DecRefCount(oldHandle);
        }
    }

    // src: reasoned name
    char* m_kHandle;
};

// src: PC_PDB_2019 0x142973320
void NiString::Reverse()
{
    if (m_kHandle == 0 || Length() < 2)
        return;

    CopyOnWrite();

    unsigned int uiEnd = Length() - 1;
    for (unsigned int uiBegin = 0; uiBegin < uiEnd; uiBegin++, uiEnd--)
    {
        char c = m_kHandle[uiBegin];
        m_kHandle[uiBegin] = m_kHandle[uiEnd];
        m_kHandle[uiEnd] = c;
    }
}
}   // namespace ns_NiString_Reverse

// @f4 0x1429733d0
namespace ns_NiString_TrimLeft {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    void TrimLeft(char c);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::TrimLeft: removes every leading c.
// src: PC_PDB_2019 0x1429733d0
void NiString::TrimLeft(char c)
{
    if (c == '\0' || m_kHandle == 0)
        return;

    CopyOnWrite();

    unsigned int uiTrimCount = 0;
    bool bContinue = true;
    for (unsigned int ui = 0; ui < Length() && bContinue; ui++)
    {
        if (m_kHandle[ui] == c)
            uiTrimCount++;
        else
            bContinue = false;
    }

    if (uiTrimCount > 0)
    {
        memmove(m_kHandle, m_kHandle + uiTrimCount, Length() - uiTrimCount + 1);
        CalcLength();
    }
}
}   // namespace ns_NiString_TrimLeft

// @f4 0x1429734d0
namespace ns_NiString_TrimRight {
void NiFree(void* memory);

class NiString {
public:
    struct StringHeader {
        uint64_t unk00;
        int64_t refCount;
        uint64_t length;
    };

    __forceinline static StringHeader* Header(char* handle) {
        return reinterpret_cast<StringHeader*>(handle) - 1;
    }
    __forceinline static size_t GetLength(char* handle) {
        size_t length = 0;
        if (handle) {
            length = Header(handle)->length;
        }
        return length;
    }
    __forceinline uint32_t Length() const {
        return static_cast<uint32_t>(GetLength(handle));
    }
    __forceinline static void DecRefCount(char* handle) {
        if (handle) {
            StringHeader* header = Header(handle);
            _InterlockedDecrement64(&header->refCount);
            if (header->refCount == 0) {
                NiFree(header);
            }
        }
    }
    __forceinline void CopyOnWrite(bool force = false) {
        if ((handle && static_cast<uint64_t>(Header(handle)->refCount) > 1) || force) {
            char* old = handle;
            handle = NiString_AllocateAndCopyHandle(handle);
            DecRefCount(old);
        }
    }
    __forceinline void CalcLength() {
        if (handle) {
            Header(handle)->length = strlen(handle);
        }
    }

    static char* NiString_AllocateAndCopyHandle(char* handle);
    void TrimRight(char c);

    char* handle;
};

// Removes trailing c characters.
void NiString::TrimRight(char c) {
    if (c == 0) {
        return;
    }
    if (!handle) {
        return;
    }
    CopyOnWrite();
    uint32_t count = 0;
    bool keepGoing = true;
    for (int32_t i = Length() - 1; i >= 0 && keepGoing; --i) {
        if (handle[i] == c) {
            ++count;
        } else {
            keepGoing = false;
        }
    }
    if (count > 0) {
        *(handle + Length() - count) = 0;
        CalcLength();
    }
}
}   // namespace ns_NiString_TrimRight

// @f4 0x1429735b0
namespace ns_NiString_Concatenate_NiString {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    void Concatenate(const char* pcString);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Concatenate: appends pcString, also when pcString points into this string's own buffer.
// src: PC_PDB_2019 0x1429735b0
void NiString::Concatenate(const char* pcString)
{
    if (pcString == 0)
        return;

    unsigned int uiLength = (unsigned int)strlen(pcString);
    if (uiLength > 0)
    {
        StringHandle kHandle = m_kHandle;
        bool bHandleHeld = false;
        if (pcString == m_kHandle)
        {
            IncRefCount(kHandle);
            if (!Resize(uiLength))
                CopyOnWrite(true);
            bHandleHeld = true;
        }
        else
        {
            if (!Resize(uiLength))
                CopyOnWrite();
        }

        strcpy_s(m_kHandle + Length(), uiLength + 1, pcString);
        CalcLength();

        if (bHandleHeld)
            DecRefCount(kHandle);
    }
}
}   // namespace ns_NiString_Concatenate_NiString

// @f4 0x142973700
namespace ns_NiString_Concatenate_NiString_2 {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x142973700
void NiString::Concatenate(char ch)
{
    if (!Resize(1))
        CopyOnWrite();
    size_t stLength = Length();
    m_kHandle[stLength] = ch;
    m_kHandle[stLength + 1] = 0;
    CalcLength();
}
}   // namespace ns_NiString_Concatenate_NiString_2

// @f4 0x1429737b0
namespace ns_NiString_ToBool {
extern "C" {
extern const char string_183[];
extern const char string_182[];
}

struct NiString {
    const char* m_kHandle;
    bool ToBool(bool& b) const;
};

// Parses a boolean value from the string after skipping leading whitespace.
// src: PC_PDB_2019 0x1429737b0
bool NiString::ToBool(bool& b) const {
    size_t len = 0;
    if (m_kHandle) {
        len = *reinterpret_cast<const size_t*>(m_kHandle - 8);
    }
    bool ws = true;
    uint32_t i = 0;
    if (static_cast<uint32_t>(len) != 0) {
        const char* p = m_kHandle;
        do {
            if (!ws) break;
            char c = *p;
            if (c != '\t' && c != ' ') ws = false;
            ++i;
            ++p;
        } while (i < static_cast<uint32_t>(len));
    }
    const char* s = m_kHandle + i - 1;
    if (strlen(s) < 4) return false;
    if (_strnicmp(s, string_183, 4) == 0) {
        b = true;
        return true;
    }
    if (_strnicmp(s, string_182, 4) == 0) {
        b = false;
        return true;
    }
    return false;
}
}   // namespace ns_NiString_ToBool

// @f4 0x142973910
namespace ns_NiString_ToInt {
class NiString {
public:
    char* handle;

    unsigned int FindOneOf(const char* characters, unsigned int start = 0) const
    {
        if (!characters || !*characters || !handle)
            return static_cast<unsigned int>(-1);
        const char* found = strpbrk(handle + start, characters);
        if (found) {
            int offset = static_cast<int>(found - handle);
            if (offset >= 0)
                return offset;
        }
        return static_cast<unsigned int>(-1);
    }

    bool ToInt(int& value);
};

// src: PC_PDB_2019 0x142973910
bool NiString::ToInt(int& value)
{
    if (!handle)
        return false;
    value = atoi(handle);
    if (value == 0 && FindOneOf("-0") == static_cast<unsigned int>(-1))
        return false;
    return true;
}
}   // namespace ns_NiString_ToInt

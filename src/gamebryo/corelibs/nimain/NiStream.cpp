// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <type_traits>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <Windows.h>
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <new>
#include <cstring>
#include "NiObject.h"
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x141bb94c0
namespace ns_NiStream_RemoveAllObjects {
extern "C" {
__declspec(dllimport) void EnterCriticalSection(void* cs);
__declspec(dllimport) void LeaveCriticalSection(void* cs);
void NiTLargeArray_RemoveAll(void* obj);
void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_RemoveAll(void* obj);
}

extern char NiStream_ms_kCleanupCriticalSection;

struct Context {
    char pad0[0x340];
    uint32_t* array;      // 0x340
    uint32_t capacity;    // 0x348
    uint32_t count;       // 0x34c
    uint32_t field_350;   // 0x350
    char pad354[4];       // 0x354
    char obj358[0x20];    // 0x358
    char obj378[0x40];    // 0x378
};

void NiStream_RemoveAllObjects(Context* ctx)
{
    EnterCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    NiTLargeArray_RemoveAll(&ctx->obj358);
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_RemoveAll(&ctx->obj378);

    for (uint32_t i = 0; i < ctx->count; ++i) {
        ctx->array[i] = 0;
    }

    ctx->count = 0;
    ctx->field_350 = 0;

    LeaveCriticalSection(&NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_NiStream_RemoveAllObjects

// @f4 0x141bb9640
namespace ns_NiStream_Save_char {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) int strncpy_s(char* dest, size_t size, const char* src, size_t count);
extern "C" void NiPath_Standardize(void* self);
extern "C" void* NiFile_GetFile(void* self, int a, int b);

struct Cls {
    uint8_t unk00[0x208];
    char buf208[0x104];
    uint8_t unk30c[0x2e4];
    char buf5f0[0x104];
};

extern "C" bool NiStream_Save_char(Cls* self, const char* src)
{
    char* rdi = self->buf208;
    strcpy_s(rdi, 0x104, src);
    NiPath_Standardize(rdi);
    if (rdi != nullptr && rdi[0] != 0) {
        strncpy_s(self->buf5f0, 0x104, rdi, 0x103);
        NiPath_Standardize(self->buf5f0);
    } else {
        self->buf5f0[0] = 0;
    }
    void* obj = NiFile_GetFile(rdi, 1, 0x8000);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[1])(obj)) {
            void** selfVtbl = *reinterpret_cast<void***>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*)>(selfVtbl[4])(self, obj);
            void** objVtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(obj, 1);
            return r;
        }
        void** objVtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(obj, 1);
    }
    return false;
}
}   // namespace ns_NiStream_Save_char

// @f4 0x141bb9730
namespace ns_NiStream_Load_uint64 {
// The memory stream the target fills.  src: reasoned name
struct NiMemStream {
    char bytes[0x38];
};

// The object whose first virtual consumes the stream.  src: reasoned name
struct StreamConsumer {
    virtual void Unused00();
    virtual bool Consume(NiMemStream* stream);  // slot 1
};

// Initialises a memory stream over the given block.  src: reasoned name
extern "C" void NiMemStream_ctor_uint64(NiMemStream* self, void* data, size_t size);

// Destroys the memory stream.  src: reasoned name
extern "C" void NiMemStream_dtor(NiMemStream* self);

// Builds a stream over the arguments and hands it to the consumer.
// src: reasoned name
bool NiStream_Load_uint64(StreamConsumer* self, void* data, size_t size)
{
    NiMemStream stream;
    NiMemStream_ctor_uint64(&stream, data, size);

    bool result = self->Consume(&stream);

    NiMemStream_dtor(&stream);
    return result;
}
}   // namespace ns_NiStream_Load_uint64

// @f4 0x141bb97e0
namespace ns_NiStream_Load_NiBinaryStream {
class NiObject;
class NiSearchPath;

// NiBinaryStream and NiStream are not in the shared headers yet; the layouts are the
// 2019 PDB's.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;              // 0x08

    unsigned long long m_uiAbsoluteCurrentPos;      // 0x08
};

// Stand-ins for the member types of NiStream: only their sizes matter here.
struct BSStreamHeader { char m_acOpaque[456]; };
struct NiStreamGroupArray { char m_acOpaque[48]; };
struct NiStreamObjectArray { char m_acOpaque[32]; };
struct NiStreamSizeArray { char m_acOpaque[32]; };
struct NiStreamStringArray { char m_acOpaque[32]; };

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* pkIstr);      // 0x08
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual bool LoadStream();                      // 0x70

    BSStreamHeader      m_BSStreamHeader;               // 0x008
    NiStreamGroupArray  m_kGroups;                      // 0x1d0
    unsigned int        m_uiNifFileVersion;             // 0x200
    unsigned int        m_uiNifFileUserDefinedVersion;  // 0x204
    char                m_acFileName[260];              // 0x208
    bool                m_bSaveLittleEndian;            // 0x30c
    bool                m_bSourceIsLittleEndian;        // 0x30d
    NiSearchPath*       m_pkSearchPath;                 // 0x310
    NiStreamObjectArray m_kObjects;                     // 0x318
    NiStreamSizeArray   m_kObjectSizes;                 // 0x338
    NiStreamObjectArray m_kTopObjects;                  // 0x358
    NiStreamStringArray m_kFixedStrings;                // 0x378
    NiBinaryStream*     m_pkIstr;                       // 0x398
    NiBinaryStream*     m_pkOstr;                       // 0x3a0
};

// src: PC_PDB_2019 0x141bb97e0
bool NiStream::Load(NiBinaryStream* pkIstr)
{
    // Q14: the result is set to false before the stream is tested, the bad-stream branch
    // comes first, and each branch clears m_pkIstr itself. With one clear after the if, or
    // with the good-stream test first, the result no longer holds its register across the
    // stream test and the first virtual call is made through a different register.
    bool bResult = false;
    if (!*pkIstr)
    {
        m_pkIstr = 0;
    }
    else
    {
        m_pkIstr = pkIstr;
        bResult = LoadStream();
        m_pkIstr = 0;
    }
    return bResult;
}
}   // namespace ns_NiStream_Load_NiBinaryStream

// @f4 0x141bb9830
namespace ns_NiStream_Save_NiBinaryStream {
// Saves the stream's objects to an output stream: the output is set for the save and cleared after it; returns what the save returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0F and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// NiStream::Save(NiBinaryStream*): its address is slot 04 of the symbol map's NiStream vtable (src: CommonLibF4 NiStream.h).
bool NiStream::Save(NiBinaryStream* output)
{
    ostr = output;
    bool result = SaveStream();
    ostr = NULL;
    return result;
}
}   // namespace ns_NiStream_Save_NiBinaryStream

// @f4 0x141bb9890
namespace ns_NiStream_GetVersionFromString {
namespace crt {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) char* strtok_s(char* str, const char* delim, char** context);
extern "C" __declspec(dllimport) int atoi(const char* str);
}

extern "C" const char str_empty_2[];

// Parses a dotted string such as "1.2.3.4" into one 32-bit value, first part in the top byte.
unsigned int NiStream_GetVersionFromString(const char* text)
{
    char buffer[16];
    char* context;
    crt::strcpy_s(buffer, 16, text);
    int shift = 0x18;
    unsigned int result = 0;
    char* token = crt::strtok_s(buffer, str_empty_2, &context);
    while (token) {
        result |= crt::atoi(token) << shift;
        shift -= 8;
        token = crt::strtok_s(0, str_empty_2, &context);
    }
    return result;
}
}   // namespace ns_NiStream_GetVersionFromString

// @f4 0x141bb9910
namespace ns_NiStream_SetLastError {
struct Obj {
    char m_pad[0x4e8];
    int m_value;
};

void NiStream_SetLastError(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_NiStream_SetLastError

// @f4 0x141bb9920
namespace ns_NiStream_LoadCString {
extern "C" void* NiMalloc_uint64(int64_t size);

struct Cls {
    uint8_t unk00[0x398];
    void* unk398;
};

struct Reader {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" void NiStream_LoadCString(Cls* self, void** out)
{
    Reader* reader = static_cast<Reader*>(self->unk398);
    int32_t count;
    void** vtbl = *reinterpret_cast<void***>(reader);
    uint64_t read = reinterpret_cast<uint64_t(*)(void*, int32_t*, int)>(vtbl[5])(reader, &count, 4);
    reader->unk08 += read;
    if (count > 0) {
        void* buf = NiMalloc_uint64(static_cast<int64_t>(count + 1));
        *out = buf;
        Reader* reader2 = static_cast<Reader*>(self->unk398);
        void** vtbl2 = *reinterpret_cast<void***>(reader2);
        uint64_t read2 = reinterpret_cast<uint64_t(*)(void*, void*, int64_t)>(vtbl2[5])(reader2, buf, static_cast<int64_t>(count));
        reader2->unk08 += read2;
        reinterpret_cast<uint8_t*>(*out)[static_cast<int64_t>(count)] = 0;
        return;
    }
    *out = nullptr;
}
}   // namespace ns_NiStream_LoadCString

// @f4 0x141bb99c0
namespace ns_NiStream_SaveCString {
// src: PC_PDB_2019 0x141bb99c0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveCString(const char* pcString);

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

void NiStream::SaveCString(const char* pcString)
{
    unsigned int uiLength = pcString ? (unsigned int)strlen(pcString) : 0;
    NiStreamSaveBinary(*m_pkOstr, uiLength);
    if (uiLength)
        m_pkOstr->Write(pcString, uiLength);
}
}   // namespace ns_NiStream_SaveCString

// @f4 0x141bb9af0
namespace ns_NiStream_SaveFixedString {
// src: PC_PDB_2019 0x141bb9af0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;
    bool operator!() const;
    bool operator==(const BSFixedString& kString) const { return pString == kString.pString; }

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedString(const BSFixedString& kString);

    unsigned int GetStringID(const BSFixedString& kString)
    {
        if (kString.QString() == 0)
            return (unsigned int)-1;
        for (unsigned int ui = 0; ui < m_kFixedStrings.GetSize(); ui++)
        {
            if (kString == m_kFixedStrings.GetAt(ui))
                return ui;
        }
        return (unsigned int)-1;
    }

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// The link ID written for a null string.
extern const unsigned int NiStream_NULL_LINKID;

void NiStream::SaveFixedString(const BSFixedString& kString)
{
    if (!kString)
    {
        NiStreamSaveBinary(*m_pkOstr, NiStream_NULL_LINKID);
    }
    else
    {
        unsigned int uiStringID = GetStringID(kString);
        NiStreamSaveBinary(*m_pkOstr, uiStringID);
    }
}
}   // namespace ns_NiStream_SaveFixedString

// @f4 0x141bb9cd0
namespace ns_NiStream_RegisterFixedString {
// Layout of the part of BSStream this function touches: the container at +0x378 receives items that are not
// already in the array at +0x380 (a data pointer, a capacity and a count).
struct BSStream {
    unsigned char prefix[0x378];
    void* insertContainer;
    void** arrayData;
    uint32_t arrayCapacity;
    uint32_t arraySize;
};

// Out-of-line helpers this function calls.
void* BSFixedString_QString(void** item);
void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(void* container, void** item);

// Returns true after either finding the item in the array or adding it to the insert container.
bool NiStream_RegisterFixedString(BSStream* self, void** item) {
    if (BSFixedString_QString(item) != NULL) {
        int index = -1;
        for (uint32_t i = 0; i < self->arraySize; ++i) {
            if (*item == self->arrayData[i]) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            return true;
        }
    }
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(&self->insertContainer, item);
    return true;
}
}   // namespace ns_NiStream_RegisterFixedString

// @f4 0x141bb9f50
namespace ns_NiStream_GetLinkIDFromObject {
// The link ID registered for an object while saving, or 0xFFFFFFFF when it has none (or no object is given).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's hash map of pointers (layout and virtual slots after CommonLibF4 NiTMapBase.h).
template <class Key, class T>
class NiTPointerMap
{
public:
    struct Item
    {
        Item* next;
        Key first;
        T second;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t hash_function(Key key) const;
    virtual bool key_eq(Key left, Key right) const;

    // Finds the key; on success stores its value and returns true.
    bool Lookup(Key key, T& value) const
    {
        uint32_t bucket = hash_function(key);
        for (Item* item = _data[bucket]; item; item = item->next)
        {
            if (key_eq(key, item->first))
            {
                value = item->second;
                return true;
            }
        }
        return false;
    }

    uint32_t _capacity;
    Item** _data;
};

// src: RTTI (NiStream); registerMap after CommonLibF4 NiStream.h.
class NiStream
{
public:
    virtual ~NiStream();
    uint32_t GetLinkIDFromObject(const NiObject* object) const;

    unsigned char unknown008[0x3A8];
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
};

uint32_t NiStream::GetLinkIDFromObject(const NiObject* object) const
{
    if (!object)
        return 0xFFFFFFFF;
    uint32_t id = 0xFFFFFFFF;
    registerMap.Lookup(object, id);
    return id;
}
}   // namespace ns_NiStream_GetLinkIDFromObject

// @f4 0x141bb9fe0
namespace ns_NiStream_ReadLinkID {
struct Object;
class Type1_398;
struct Local8;
struct Type;
struct Elem4_8;

struct Object
{
	char pad00[0x398];
	Type1_398* p398;
};

class Type1_398
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned __int64 V5(void*, unsigned int);
	unsigned __int64 u8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem4_8
{
	unsigned int u0;
};

extern __declspec(thread) Type* pLinkIDAS;

void NiStream_ReadLinkID(Object* apThis)
{
	Local8 kLocal8;
	Type1_398* v0 = (Type1_398*)apThis->p398;
	unsigned __int64 r0 = v0->V5(&kLocal8, 4);
	v0->u8 = v0->u8 + r0;
	Type* v1 = (Type*)pLinkIDAS;
	unsigned int v2 = v1->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&v1->k0);
	unsigned int r1 = v1->k18.AddUninitialized(kLocalm18, v2, 4);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem4_8* v3 = (Elem4_8*)&((Elem4_8*)v1->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	unsigned int v4 = kLocal8.u0;
	v3->u0 = v4;
	}
	}
}
}   // namespace ns_NiStream_ReadLinkID

// @f4 0x141bba070
namespace ns_NiStream_ReadMultipleLinkIDs {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern __declspec(thread) unsigned char pLinkIDBlocksAS[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void NiStream_ReadLinkID(__int64);

int NiStream_ReadMultipleLinkIDs(__int64 a0)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1013;
    unsigned int v1023;
    unsigned int v1025;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    unsigned int v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    int v_lh0;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    __int64 t9;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 920));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)&v_lh0);
    v1006 = (__int64)(*(__int64*)((char*)(v1003)));
    v1007 = (unsigned int)((int)4);
    v1008 = (__int64)(v1003);
    v1013 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1006) + 40)))((__int64)(v1008), (__int64)(v1005), (int)((int)(v1007)));
    v1023 = (unsigned int)((int)4);
    *(__int64*)((char*)(v1003) + 8) += v1013;
    v1025 = (unsigned int)((int)2816);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)(*(__int64*)pLinkIDBlocksAS));
    v1029 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1030 = (unsigned int)(*(int*)((char*)(v1028) + 16));
    v1031 = (__int64)(v1028 + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1028);
    v1036 = (int)BSTArrayBase_AddUninitialized((__int64)(v1031), (__int64)(v1027), (int)((int)(v1030)), (int)((int)(v1023)));
    if (v1036 != (unsigned int)(-1)) {
        v1045 = (unsigned int)(v1036);
        v1046 = (__int64)(*(__int64*)((char*)(v1028) + 8));
        t9 = (__int64)(v1045 << (int)2);
        v1047 = (__int64)(v1046 + t9);
        if (v1047 != (__int64)0) {
            v1048 = (unsigned int)(v_lh0);
            *(int*)((char*)(v1047)) = (int)(v1048);
        }
    }
    v1049 = (unsigned int)(v_lh0);
    v1050 = (unsigned int)((unsigned int)0);
    if (v1049 != (unsigned int)0) {
        do {
            v1051 = (__int64)(v1004);
            NiStream_ReadLinkID((__int64)(v1051));
            v1049 = (unsigned int)(v_lh0);
            v1050 = (unsigned int)(v1050 + (unsigned int)1);
        } while (v1050 < v1049);
    }
    return (int)((int)(v1049));
}
}   // namespace ns_NiStream_ReadMultipleLinkIDs

// @f4 0x141bba130
namespace ns_NiStream_ResolveLinkID {
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiStream_ResolveLinkID(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_25*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint32_t value5 = outputValue1;
    if (!(value5 != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x320);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    return value7;
}
}   // namespace ns_NiStream_ResolveLinkID

// @f4 0x141bba1a0
namespace ns_NiStream_GetObjectFromLinkID {
// TLS index for the game's thread-local block  // src: PDB 1.10.155
extern "C" unsigned tls_index;

// Thread-local NiStream link ID table at .tls offset 0xb08
// The pointer at this offset points to a struct whose offset+8 holds the uint32_t array
struct NiStreamLinkTable
{
    char pad0[8];
    uint32_t* pLinkIDs;  // 0x8
};

extern __declspec(thread) NiStreamLinkTable* pLinkIDAS;

// NiStream class (partial, fields used by this function)  // src: PDB 1.10.155
struct NiStream
{
    char pad0[0x320];
    void** m_kObjects;      // 0x320 (NiTLargeObjectArray of NiPointer<NiObject>)
    char pad328[0x80];
    unsigned int m_uiLinkIndex;  // 0x3a8
};

// NiPointer<NiObject> wrapper  // src: PDB 1.10.155
struct NiPointer_NiObject
{
    void* m_pObject;
};

// NiStream::GetObjectFromLinkID  // src: PDB 1.10.155
void* NiStream_GetObjectFromLinkID(NiStream* self)
{
    unsigned int linkIndex = self->m_uiLinkIndex;
    self->m_uiLinkIndex = linkIndex + 1;

    NiStreamLinkTable* pLinkTable = pLinkIDAS;
    uint32_t* pLinkIDs = pLinkTable->pLinkIDs;
    unsigned int linkID = pLinkIDs[linkIndex];

    if (linkID == 0xffffffff)
        return nullptr;

    NiPointer_NiObject* pObject = &((NiPointer_NiObject*)self->m_kObjects)[linkID];
    return pObject->m_pObject;
}
}   // namespace ns_NiStream_GetObjectFromLinkID

// @f4 0x141bba200
namespace ns_NiStream_GetNumberOfLinkIDs {
extern __declspec(thread) void *pLinkIDBlocksAS;

uint32_t NiStream_GetNumberOfLinkIDs(void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t index = *reinterpret_cast<uint32_t *>(bytes + 0x3ac);
  *reinterpret_cast<uint32_t *>(bytes + 0x3ac) = index + 1;
  void *entry = pLinkIDBlocksAS;
  uint32_t *values =
      *reinterpret_cast<uint32_t **>(static_cast<char *>(entry) + 8);
  return values[index];
}
}   // namespace ns_NiStream_GetNumberOfLinkIDs

// @f4 0x141bba240
namespace ns_NiStream_SetNumberOfLinkIDs {
// The allocator behind BSScrapArray: the per-thread scratch array. The block
// lives at +0x08, the count in the shared BSTArrayBase tail.
class BSScrapArrayAllocator {
public:
    void* unk00;        // +0x00
    void* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unk14;     // +0x14
    BSTArrayBase base;  // +0x18

    // Appends one 32-bit value to the current thread's scratch array.
    void Add(uint32_t value);
};

// The current thread's scratch array.  src: reasoned name (thread-local at SECREL 0xb00)
extern __declspec(thread) BSScrapArrayAllocator* pLinkIDBlocksAS;

void BSScrapArrayAllocator::Add(uint32_t value)
{
    BSScrapArrayAllocator* array = pLinkIDBlocksAS;

    uint32_t index = array->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity, sizeof(uint32_t));
    if (index != 0xffffffffu) {
        uint32_t* slot = (uint32_t*)((char*)array->data + index * sizeof(uint32_t));
        if (slot)
            *slot = value;
    }
}
}   // namespace ns_NiStream_SetNumberOfLinkIDs

// @f4 0x141bba2c0
namespace ns_NiStream_GetGroupFromID {
struct Holder {
    uint8_t data[0x1d0];
    uint32_t flags;
    uint32_t unused;
    void* inlineData[1];

    void* Get(uint32_t index);
};

void* Holder::Get(uint32_t index)
{
    void** base;
    if (flags & 0x80000000) {
        base = (void**)((uint8_t*)this + 0x1d8);
    } else {
        base = *(void***)((uint8_t*)this + 0x1d8);
    }
    return base[index];
}

void* NiStream_GetGroupFromID(Holder* obj, uint32_t index)
{
    return obj->Get(index);
}
}   // namespace ns_NiStream_GetGroupFromID

// @f4 0x141bba2f0
namespace ns_NiStream_GetIDFromGroup {
// A group descriptor: the stream keeps one pointer to each group it has loaded.
class NiObjectGroup {
public:
    unsigned int m_uiSize;
    unsigned int m_uiReserved0;
    void* m_pvBuffer;
    void* m_pvFree;
    unsigned int m_uiRefCount;
    unsigned int m_uiReserved1;
};

// The stream's small group table: up to four descriptors are kept inline, while a larger
// table is held in a separate allocation. The upper bit of m_uiFlags selects inline storage.
class GroupTable {
public:
    unsigned int m_uiFlags;
    unsigned int m_uiReserved;
    union {
        NiObjectGroup* m_apInline[4];
        NiObjectGroup** m_ppHeap;
    };
    unsigned int m_uiSize;
    unsigned int m_uiReserved2;

    unsigned int Count() const { return m_uiSize; }

    NiObjectGroup* At(unsigned int uiIndex) const
    {
        NiObjectGroup** pp = (m_uiFlags >> 31) ? const_cast<NiObjectGroup**>(m_apInline) : m_ppHeap;
        return pp[uiIndex];
    }
};

// The subset of NiStream needed here; the group table begins at offset 0x1d0.
class NiStream {
public:
    char m_acBeforeGroups[0x1d0];
    GroupTable m_kGroups;
    char m_acAfterGroups[0x4f8];

    unsigned int GetIDFromGroup(NiObjectGroup* pkGroup) const;
};

// src: PC_PDB_2019 0x141bba2f0
unsigned int NiStream::GetIDFromGroup(NiObjectGroup* pkGroup) const
{
    for (unsigned int uiIndex = 0; uiIndex < m_kGroups.Count(); ++uiIndex)
    {
        if (pkGroup == m_kGroups.At(uiIndex))
            return uiIndex;
    }
    return 0;
}
}   // namespace ns_NiStream_GetIDFromGroup

// @f4 0x141bba340
namespace ns_NiStream_SetTexture {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
};

extern Type* ITextureDB_pHandler;

void NiStream_SetTexture()
{
	ITextureDB_pHandler->V1();
}
}   // namespace ns_NiStream_SetTexture

// @f4 0x141bba360
namespace ns_NiStream_GetTexture {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type* ITextureDB_pHandler;

void NiStream_GetTexture()
{
	ITextureDB_pHandler->V2();
}
}   // namespace ns_NiStream_GetTexture

// @f4 0x141bba380
namespace ns_NiStream_SetSearchPath {
// Does nothing (an empty override or callback).
void NiStream_SetSearchPath()
{
}
}   // namespace ns_NiStream_SetSearchPath

// @f4 0x141bba390
namespace ns_NiStream_RegisterLoader {
extern void* NiStream_ms_pkLoaders;
void NiTStringTemplateMap_SetAt_NiObject(void*, void*, void*);

int NiStream_RegisterLoader(void* apArg1, void* apArg2)
{
    NiTStringTemplateMap_SetAt_NiObject(NiStream_ms_pkLoaders, apArg1, apArg2);
    return 0;
}
}   // namespace ns_NiStream_RegisterLoader

// @f4 0x141bba3c0
namespace ns_NiStream_UnregisterLoader {
extern void* NiStream_ms_pkLoaders;
void NiTMapBase_RemoveAt_char(void*, void*);

void NiStream_UnregisterLoader(void* apArg1)
{
    NiTMapBase_RemoveAt_char(NiStream_ms_pkLoaders, apArg1);
}
}   // namespace ns_NiStream_UnregisterLoader

// @f4 0x141bba3e0
namespace ns_NiStream_RegisterPostProcessFunction {
extern void* NiStream_ms_pkPostProcessFunctions;
void NiTArray_AddFirstEmpty_NiStream(void* manager, void* const* item);

void NiStream_RegisterPostProcessFunction(void* item)
{
    NiTArray_AddFirstEmpty_NiStream(NiStream_ms_pkPostProcessFunctions, &item);
}
}   // namespace ns_NiStream_RegisterPostProcessFunction

// @f4 0x141bba410
namespace ns_NiStream_UnregisterPostProcessFunction {
struct StreamArr {
    uint8_t unk00[8];
    void** data8;
    uint16_t unk10;
    uint16_t count12;
    uint16_t active14;
};

extern "C" StreamArr* NiStream_ms_pkPostProcessFunctions;

// src: PC_PDB_2019 0x141bba410
void target(void* fn) {
    StreamArr* arr = NiStream_ms_pkPostProcessFunctions;
    uint16_t n = arr->count12;
    for (uint32_t i = 0; i < n; ++i) {
        if (arr->data8[i] == fn) {
            if (i < n) {
                void* p = arr->data8[i];
                arr->data8[i] = nullptr;
                if (p) {
                    --arr->active14;
                }
                if (i == static_cast<uint16_t>(arr->count12 - 1)) {
                    arr->count12 = static_cast<uint16_t>(arr->count12 - 1);
                }
            }
            return;
        }
    }
}
}   // namespace ns_NiStream_UnregisterPostProcessFunction

// @f4 0x141bba5b0
namespace ns_NiStream_SDMShutdown {
class DispatchInterface_32 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t NiStream_ms_pkLoaders;
extern uint64_t NiStream_ms_pkPostProcessFunctions;

void NiStream_SDMShutdown()
{
    const uint64_t value1 = NiStream_ms_pkLoaders;
    if (value1 == 0) {
        const uint64_t value2 = NiStream_ms_pkPostProcessFunctions;
        if (value2 == 0) {
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        reinterpret_cast<DispatchInterface_32*>(value2)->Invoke(1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    reinterpret_cast<DispatchInterface_18*>(value1)->Invoke(1);
    const uint64_t value4 = NiStream_ms_pkPostProcessFunctions;
    if (value4 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_32*>(value4)->Invoke(1);
    return;
}
}   // namespace ns_NiStream_SDMShutdown

// @f4 0x141bba5f0
namespace ns_NiStream_CreateObjectByRTTI {
typedef void* (*Callback)();

struct Node
{
    Node* next;       // 0x00
    void* key;                  // 0x08
    Callback value;   // 0x10
};

class Table
{
public:
    virtual void v0();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);

    void* pad08;
    Node** buckets;   // 0x10
};

extern Table* NiStream_ms_pkLoaders;

void* NiStream_CreateObjectByRTTI(void* key)
{
    Table* table = NiStream_ms_pkLoaders;
    uint32_t index = table->Hash(key);
    for (Node* node = table->buckets[index]; node; node = node->next)
    {
        if (table->Equals(key, node->key))
            return node->value();
    }
    return 0;
}
}   // namespace ns_NiStream_CreateObjectByRTTI

// @f4 0x141bba680
namespace ns_NiStream_SetFilePath {
struct FileSettings
{
    std::aligned_storage<0x5f0, 8>::type fileState;
    char path[260];

    void NiStream_SetFilePath(const char* sourcePath);
};

void NiPath_Standardize(char* path);

void FileSettings::NiStream_SetFilePath(const char* sourcePath)
{
    if (sourcePath && *sourcePath)
    {
        strncpy_s(path, sizeof(path), sourcePath, sizeof(path) - 1);
        NiPath_Standardize(path);
    }
    else
    {
        path[0] = '\0';
    }
}
}   // namespace ns_NiStream_SetFilePath

// @f4 0x141bba6e0
namespace ns_NiStream_GetNextSearchPath {
extern uint8_t NiStream_bUseDefaultPath;

uint8_t NiStream_GetNextSearchPath(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = NiStream_bUseDefaultPath;
    if (!(value1 == 0)) {
        static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(arg2), static_cast<size_t>(0x104), reinterpret_cast<const char*>(arg1 + 0x5f0), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x104) - 0x1))));
        NiStream_bUseDefaultPath = 0;
        return 1;
    }
    return 0;
}
}   // namespace ns_NiStream_GetNextSearchPath

// @f4 0x141bba730
namespace ns_NiStream_LoadHeader {
struct NifInput {
    virtual ~NifInput();
    virtual void seekRelative();
    virtual void seekAbsolute();
    virtual void position();
    virtual void size();
    virtual size_t readBytes(void* destination, size_t count);
    size_t bytesRead;

    void read(void* destination, unsigned count) {
        bytesRead += readBytes(destination, count);
    }
};

struct NifHeaderState {
    void* dispatch;
    unsigned bsVersion;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[308];
    unsigned version;
    unsigned userVersion;
    char streamTables[0x110];
    char objects[0x80];
    NifInput* input;
    char streamState[0x148];
    unsigned error;
    char message[260];

    bool fail(unsigned code, const char* reason) {
        error = code;
        strcpy_s(message, sizeof(message), reason);
        return false;
    }
};

extern unsigned NiStream_ms_uiNifMinVersion, NiStream_ms_uiNifMaxVersion, NiStream_ms_uiNifMinUserDefinedVersion, NiStream_ms_uiNifMaxUserDefinedVersion;
extern void NiBinaryStream_GetLine(NifInput*, char*, unsigned);
extern void NiTLargeArray_SetSize(void*, unsigned);

bool NiStream_LoadHeader(NifHeaderState* state) {
    char header[128];
    NiBinaryStream_GetLine(state->input, header, sizeof(header));
    if (!strstr(header, "File Format"))
        return state->fail(2, "Not a NIF file");

    state->input->read(&state->version, 4);
    if (state->version < NiStream_ms_uiNifMinVersion)
        return state->fail(3, "NIF version is too old.");
    if (state->version > NiStream_ms_uiNifMaxVersion)
        return state->fail(4, "Unknown NIF version.");

    unsigned char endian = 1;
    if (state->version >= 0x14000003) {
        state->input->read(&endian, 1);
        if (endian != 1)
            return state->fail(6, "Endian mismatch.");
    }
    if (state->version >= 0x0a000108) {
        state->input->read(&state->userVersion, 4);
        if (state->version == 0x0a000165)
            state->userVersion = 1;
    }
    if (state->userVersion < NiStream_ms_uiNifMinUserDefinedVersion)
        return state->fail(3, "NIF user defined version is too old.");
    if (state->userVersion > NiStream_ms_uiNifMaxUserDefinedVersion)
        return state->fail(4, "Unknown NIF user defined version.");

    unsigned objectCount;
    state->input->read(&objectCount, 4);
    NiTLargeArray_SetSize(state->objects, objectCount);
    state->bsVersion = 0;
    if (state->version > 0x0a000100 && (state->version <= 0x0a000108 || state->userVersion)) {
        if (state->version > 0x0a000101) {
            state->input->read(&state->bsVersion, 4);
            if (state->version == 0x0a000102)
                state->version = 0x0a000101;
        }
        unsigned char length;
        state->input->read(&length, 1);
        state->input->read(state->author, length);
        state->input->read(&length, 1);
        state->input->read(state->processScript, length);
        state->input->read(&length, 1);
        state->input->read(state->exportScript, length);
        if (state->bsVersion >= 103) {
            state->input->read(&length, 1);
            state->input->read(state->maxFilePath, length);
        }
        if (state->bsVersion < 72)
            return state->fail(3, "NIF BSversion is too old");
        if (state->bsVersion > 130)
            return state->fail(4, "NIF BSversion is newer than is currently supported!");
    }
    return true;
}
}   // namespace ns_NiStream_LoadHeader

// @f4 0x141bbab10
namespace ns_NiStream_SaveHeader {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        position += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

void NiBinaryStream_PutS(NiBinaryStream* output, const char* text);
extern const char str_Gamebryo_File_Format_Version_20_2_0_7[];
extern uint32_t NiStream_ms_uiNifMaxVersion;
extern uint32_t NiStream_ms_uiNifMaxUserDefinedVersion;
extern const uint32_t BSStreamHeader_uiCurrVersion;

struct BSStreamHeader {
    uint32_t version;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[260];
};

class NiStream {
public:
    void* vtable;
    BSStreamHeader header;
    uint8_t streamState[0x32c - 0x1d0];
    uint32_t objectCount;
    uint8_t objectState[0x3a0 - 0x330];
    NiBinaryStream* output;

    void SaveHeader();
};

// src: CommonLibF4 NiStream slot 0x0D and BSStreamHeader fields, Gamebryo header string.
void NiStream::SaveHeader()
{
    uint8_t littleEndian = 1;
    NiBinaryStream_PutS(output, str_Gamebryo_File_Format_Version_20_2_0_7);
    output->Write(NiStream_ms_uiNifMaxVersion);
    output->Write(littleEndian);
    output->Write(NiStream_ms_uiNifMaxUserDefinedVersion);
    {
        uint32_t count = objectCount;
        output->Write(count);
    }
    if (NiStream_ms_uiNifMaxUserDefinedVersion) {
        output->Write(BSStreamHeader_uiCurrVersion);
        uint8_t length = static_cast<uint8_t>(strlen(header.author) + 1);
        output->Write(length);
        output->WriteBytes(header.author, length);

        length = static_cast<uint8_t>(strlen(header.processScript) + 1);
        output->Write(length);
        output->WriteBytes(header.processScript, length);

        length = static_cast<uint8_t>(strlen(header.exportScript) + 1);
        output->Write(length);
        output->WriteBytes(header.exportScript, length);

        length = static_cast<uint8_t>(strlen(header.maxFilePath) + 1);
        output->Write(length);
        output->WriteBytes(header.maxFilePath, length);
    }
}
}   // namespace ns_NiStream_SaveHeader

// @f4 0x141bbad70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_NiStream_LoadStream {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiStream;
class NiCloningProcess;
class NiRTTI;
class NiSearchPath;
class NiObjectGroup;

// src: PDB 1.10.155
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition() const;
};

// src: PDB 1.10.155
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual void* IsNiNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& process);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& process);
    virtual void PostLinkObject(NiStream& stream);
};

// src: modding community
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object)
        {
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
            if (object)
                object->IncRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PDB 1.10.155
template <class T, class Size>
class NiArrayStorage
{
public:
    virtual ~NiArrayStorage();

    void RemoveAll()
    {
        for (Size index = 0; index < m_size; ++index)
            m_pBase[index] = nullptr;
        m_size = m_effectiveSize = 0;
    }

    T* m_pBase;
    Size m_maxSize;
    Size m_size;
    Size m_effectiveSize;
    Size m_growBy;
};

// src: modding community
struct BSStreamHeader
{
    uint32_t version;
    char author[64];
    uint32_t userVersion;
    char processScript[64];
    char exportScript[64];
    char maxFilePath[256];
};

// src: reasoned name from the inline group storage
struct StreamObjectGroups
{
    uint32_t capacity;
    union
    {
        NiObjectGroup** heapGroups;
        NiObjectGroup* localGroups[4];
    };
    uint32_t size;
};

// src: reasoned name from the stream's object-to-link-ID map
class RegisteredObjectMap
{
    struct Entry
    {
        Entry* next;
        const NiObject* object;
        uint32_t linkID;
    };

    virtual ~RegisteredObjectMap();
    uint32_t bucketCount;
    Entry** buckets;
    uint32_t size;
};

typedef void (*PostProcessFunction)(NiStream&, NiObject*); // src: PC_PDB_2019
extern "C" NiArrayStorage<PostProcessFunction, uint16_t>* NiStream_ms_pkPostProcessFunctions;
extern "C" CRITICAL_SECTION NiStream_ms_kCleanupCriticalSection;

// src: PC_PDB_2019 layout for the stream's scrap arrays
struct LinkIDArray : BSScrapArrayAllocator, BSTArrayBase
{
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

extern "C" __declspec(thread) LinkIDArray* pLinkIDAS;
extern "C" __declspec(thread) LinkIDArray* pLinkIDBlocksAS;

// src: PC_PDB_2019
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* stream);
    virtual bool Load(char* data, uint64_t size);
    virtual bool Load(const char* filename);
    virtual bool Save(NiBinaryStream* stream);
    virtual bool Save(char*& data, uint64_t& size);
    virtual bool Save(const char* filename);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* object);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object);
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();

    void RemoveAllObjects();

protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual uint64_t PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(uint64_t position);
    virtual bool LoadObjectSizeTable();

    bool LoadRTTI();
    bool LoadFixedStringTable();
    void LoadObjectGroups();

    BSStreamHeader m_BSStreamHeader;
    StreamObjectGroups m_kGroups;
    uint32_t m_uiNifFileVersion;
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiArrayStorage<NiPointer<NiObject>, uint32_t> m_kObjects;
    NiArrayStorage<uint32_t, uint32_t> m_kObjectSizes;
    NiArrayStorage<NiPointer<NiObject>, uint32_t> m_kTopObjects;
    NiArrayStorage<BSFixedString, uint32_t> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    uint32_t m_uiLinkIndex;
    uint32_t m_uiLinkBlockIndex;
    RegisteredObjectMap m_kRegisterMap;
    uint16_t m_usNiAVObjectFlags;
    uint16_t m_usNiTimeControllerFlags;
    uint16_t m_usNiPropertyFlags;
    uint16_t StreamFlags;
    uint32_t m_uiLoad;
    uint32_t m_uiLink;
    uint32_t m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    uint32_t m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

// src: PC_PDB_2019 0x141bbad70
bool NiStream::LoadStream()
{
    LinkIDArray linkIDA;
    BSTArrayBase_ctor(&linkIDA);
    const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> linkIDAllocator(&linkIDA);
    linkIDA.InitialReserve(linkIDAllocator, 64, sizeof(uint32_t));

    LinkIDArray linkIDBlocksA;
    BSTArrayBase_ctor(&linkIDBlocksA);
    const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> linkIDBlocksAllocator(&linkIDBlocksA);
    linkIDBlocksA.InitialReserve(linkIDBlocksAllocator, 64, sizeof(uint32_t));
    pLinkIDAS = &linkIDA;
    pLinkIDBlocksAS = &linkIDBlocksA;

    bool loaded;
    if (LoadHeader())
    {
        m_uiLink = 0;
        m_uiPostLink = 0;
        m_uiLoad = 0;
        RemoveAllObjects();

        if (LoadRTTI() && LoadObjectSizeTable() && LoadFixedStringTable())
        {
            LoadObjectGroups();

            const uint32_t objectCount = m_kObjects.m_maxSize;
            for (; m_uiLoad < objectCount; ++m_uiLoad)
            {
                NiObject* object = m_kObjects.m_pBase[m_uiLoad];
                if (object)
                {
                    object->LoadBinary(*this);
                }
                else
                {
                    m_pkIstr->GetPosition();
                    m_pkIstr->Seek(m_kObjectSizes.m_pBase[m_uiLoad]);
                }
            }

            LoadTopLevelObjects();

            for (; m_uiLink < objectCount; ++m_uiLink)
            {
                NiObject* object = m_kObjects.m_pBase[m_uiLink];
                if (object)
                    object->LinkObject(*this);
            }

            for (; m_uiPostLink < objectCount; ++m_uiPostLink)
            {
                NiObject* object = m_kObjects.m_pBase[m_uiPostLink];
                if (object)
                    object->PostLinkObject(*this);
            }

            if (NiStream_ms_pkPostProcessFunctions->m_effectiveSize > 0)
            {
                for (uint32_t topIndex = 0; topIndex < m_kTopObjects.m_size; ++topIndex)
                {
                    NiObject* object = m_kTopObjects.m_pBase[topIndex];
                    if (object)
                    {
                        for (uint32_t callbackIndex = 0; callbackIndex < NiStream_ms_pkPostProcessFunctions->m_size; ++callbackIndex)
                        {
                            PostProcessFunction callback = NiStream_ms_pkPostProcessFunctions->m_pBase[callbackIndex];
                            if (callback)
                                callback(*this, object);
                        }
                    }
                }
            }

            EnterCriticalSection(&NiStream_ms_kCleanupCriticalSection);
            m_kObjects.RemoveAll();
            m_uiLinkIndex = m_uiLinkBlockIndex = 0;
            LeaveCriticalSection(&NiStream_ms_kCleanupCriticalSection);

            loaded = true;
        }
        else
        {
            loaded = false;
        }
    }
    else
    {
        loaded = false;
    }

    if (linkIDBlocksA.QBuffer())
    {
        linkIDBlocksA.Deallocate();
        linkIDBlocksA.size = 0;
    }
    BSTArrayBase_dtor(&linkIDBlocksA);

    if (linkIDA.QBuffer())
    {
        linkIDA.Deallocate();
        linkIDA.size = 0;
    }
    BSTArrayBase_dtor(&linkIDA);
    return loaded;
}
}   // namespace ns_NiStream_LoadStream
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")

// @f4 0x141bbb0e0
namespace ns_NiStream_SaveStream {
struct Object;

struct Record {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0(Object* stream);

    long refCount;
};

struct BinaryStream {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual uint64_t unk18();
};

struct ObjectSizes {
    uint64_t unk00;
    uint32_t* sizes;
    uint32_t unk10;
    uint32_t count;
    uint32_t changedCount;
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual uint64_t unka0();
    virtual void unka8(uint64_t value);

    uint8_t unk08Data[0x318];
    Record** objects;
    uint32_t unk328;
    uint32_t objectCount;
    uint32_t unk330;
    uint32_t unk334;
    ObjectSizes objectSizes;
    uint8_t unk354[0x44];
    BinaryStream* outputStream;
    void* inputStream;
    void* resourceBuckets;
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(ObjectSizes* sizes, uint32_t count);
void NiStream_SaveRTTI(Object* stream);
void NiStream_SaveFixedStringTable(Object* stream);
void NiStream_UpdateObjectGroups(Object* stream);
void NiStream_SaveObjectGroups(Object* stream);
void NiTMapBase_RemoveAll_NiObject_uint(void* chains);

// src: PC_PDB_2019 0x141bbb0e0
bool NiStream_SaveStream(Object* stream)
{
    stream->unk80();

    ObjectSizes* sizes = &stream->objectSizes;
    NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(sizes, stream->objectCount);

    stream->unk68();
    NiStream_SaveRTTI(stream);

    uint64_t link = stream->unka0();
    NiStream_SaveFixedStringTable(stream);
    NiStream_UpdateObjectGroups(stream);
    NiStream_SaveObjectGroups(stream);

    uint32_t i = 0;
    while (i < stream->objectCount)
    {
        Record* object = stream->objects[i];
        uint64_t before = stream->outputStream->unk18();
        object->unkf0(stream);
        uint64_t after = stream->outputStream->unk18();
        uint32_t delta = (uint32_t)(after - before);

        if (i >= sizes->count)
        {
            sizes->count = i + 1;
            if (delta != 0)
                ++sizes->changedCount;
        }
        else
        {
            uint32_t* values = sizes->sizes;
            if (delta != 0)
            {
                if (values[i] == 0)
                    ++sizes->changedCount;
            }
            else
            {
                if (values[i] != 0)
                    --sizes->changedCount;
            }
        }
        sizes->sizes[i] = delta;
        ++i;
    }

    stream->unk90();
    stream->unka8(link);

    uint32_t j = 0;
    while (j < stream->objectCount)
    {
        Record* object = stream->objects[j];
        if (object)
        {
            stream->objects[j] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->unk08();
        }
        ++j;
    }

    stream->objectCount = 0;
    stream->unk330 = 0;
    NiTMapBase_RemoveAll_NiObject_uint(&stream->resourceBuckets);
    return true;
}
}   // namespace ns_NiStream_SaveStream

// @f4 0x141bbb2a0
namespace ns_NiStream_RegisterObjects {
// Registers each top-level object of the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Layouts after CommonLibF4 NiSmartPointer.h and NiTLargeArray.h.
template <class T>
class NiPointer
{
public:
    operator T*() const { return _ptr; }
    T* operator->() const { return _ptr; }

    T* _ptr;
};

template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* _data;
    uint32_t _capacity;
    uint32_t _freeIdx;
    uint32_t _size;
    uint32_t _growBy;
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    void RegisterObjects();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

void NiStream::RegisterObjects()
{
    for (uint32_t i = 0; i < topObjects._freeIdx; ++i)
        topObjects._data[i]->RegisterStreamables(*this);
}
}   // namespace ns_NiStream_RegisterObjects

// @f4 0x141bbb430
namespace ns_NiStream_SaveTopLevelObjects {
// Writes the number of top-level objects, then a link to each of them.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Layouts after CommonLibF4 NiSmartPointer.h and NiTLargeArray.h.
template <class T>
class NiPointer
{
public:
    operator T*() const { return _ptr; }

    T* _ptr;
};

template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* _data;
    uint32_t _capacity;
    uint32_t _freeIdx;
    uint32_t _size;
    uint32_t _growBy;
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    void SaveTopLevelObjects();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

void NiStream::SaveTopLevelObjects()
{
    uint32_t count = topObjects._freeIdx;
    ostr->Write(&count, sizeof(count));
    for (uint32_t i = 0; i < count; ++i)
        SaveLinkID(topObjects._data[i]);
}
}   // namespace ns_NiStream_SaveTopLevelObjects

// @f4 0x141bbb670
namespace ns_NiStream_PreSaveObjectSizeTable {
// Binary stream the object stream reads from and writes to.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition();
    virtual void GetBufferInfo(void* info);
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t absolutePosition;  // 08
};

// Object stream; only the fields used here.
struct NiStream {
    uint8_t unk000[0x32c];
    uint32_t objectCount;  // 32C
    uint8_t unk330[0x70];
    NiBinaryStream* stream;  // 3A0

    uint64_t PreSaveObjectSizeTable();
};

// Writes a zero size for every object and returns where the table starts.
uint64_t NiStream::PreSaveObjectSizeTable()
{
    uint64_t start = stream->GetPosition();
    uint32_t size = 0;
    for (uint32_t i = 0; i < objectCount; ++i) {
        NiBinaryStream* output = stream;
        output->absolutePosition += output->DoWrite(&size, 4);
    }
    return start;
}
}   // namespace ns_NiStream_PreSaveObjectSizeTable

// @f4 0x141bbb700
namespace ns_NiStream_SaveObjectSizeTable {
struct OutStream3 {
    virtual void v0(); virtual void v1();
    virtual void v10(uint64_t delta);
    virtual uint64_t v18();
    virtual void v4(); virtual void v5();
    virtual uint64_t v30(const uint32_t* val, uint32_t sz);
    uint64_t pos08;
};

struct WriterObj {
    uint8_t unk00[0x340];
    uint32_t* arr340;
    uint32_t unk348;
    uint32_t count34c;
    uint8_t unk350[0x3a0 - 0x350];
    OutStream3* stream3a0;
};

bool write_u32_arr(WriterObj* self, uint64_t a2) {
    int64_t diff = (int64_t)(self->stream3a0->v18() - a2);
    self->stream3a0->v10((uint64_t)(-diff));
    for (uint32_t i = 0; i < self->count34c; ++i) {
        uint32_t val = self->arr340[i];
        OutStream3* s = self->stream3a0;
        s->pos08 += s->v30(&val, 4);
    }
    return true;
}
}   // namespace ns_NiStream_SaveObjectSizeTable

// @f4 0x141bbb7a0
namespace ns_NiStream_LoadObjectSizeTable {
// BSStream slot 22: reads one 32-bit value per entry into a counted array.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct CountedArray
{
    void* first;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
    uint32_t nonZero;
    inline void SetAt(uint32_t index, uint32_t value)
    {
        if (index >= size)
        {
            size = index + 1;
            if (value != 0)
                ++nonZero;
        }
        else if (value != 0)
        {
            if (data[index] == 0)
                ++nonZero;
        }
        else if (data[index] != 0)
            --nonZero;
        data[index] = value;
    }
};

struct BSStream
{
    uint32_t header[0xcb];
    uint32_t count;
    uint32_t word330;
    uint32_t word334;
    CountedArray values;
    uint32_t tailWords[0x10];
    NiBinaryStream* istr;
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(CountedArray* array, uint32_t count);

bool NiStream_LoadObjectSizeTable(BSStream* self)
{
    CountedArray* values = &self->values;
    NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(values, self->count);
    uint32_t i = 0;
    for (; i < self->count; ++i)
    {
        NiBinaryStream* s = self->istr;
        uint32_t v = 0;
        s->absolutePos += s->DoRead(&v, 4);
        values->SetAt(i, v);
    }
    return true;
}
}   // namespace ns_NiStream_LoadObjectSizeTable

// @f4 0x141bbb870
namespace ns_NiStream_FreeLoadData {
// The global lock.  src: reasoned name
extern "C" char NiStream_ms_kCleanupCriticalSection[];

// Resets the sub-object.  src: reasoned name
extern "C" void NiTLargeArray_RemoveAll(void* aSub);

// The Windows lock functions.  src: CRT
extern "C" __declspec(dllimport) void EnterCriticalSection(void* aLock);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* aLock);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x318];
    char m_sub318[0x90];  // 0x318
    void* m_p3a8;         // 0x3a8
};

// Resets the sub-object under the global lock.
// src: reasoned name
void NiStream_FreeLoadData(Self* self)
{
    EnterCriticalSection(NiStream_ms_kCleanupCriticalSection);
    NiTLargeArray_RemoveAll((char*)self + 0x318);
    memset(&self->m_p3a8, 0, sizeof(self->m_p3a8));
    LeaveCriticalSection(NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_NiStream_FreeLoadData

// @f4 0x141bbb8c0
namespace ns_NiStream_SetSelectiveUpdateFlagsForOldVersions {
// Does nothing (an empty override or callback).
void NiStream_SetSelectiveUpdateFlagsForOldVersions()
{
}
}   // namespace ns_NiStream_SetSelectiveUpdateFlagsForOldVersions

// @f4 0x141bbb8d0
namespace ns_NiStream_SetSelectiveUpdateFlagsTTTFRecursive {
// src: PC_PDB_2019 0x141bbb8d0
// NiStream::SetSelectiveUpdateFlagsTTTFRecursive — clear 0x10, set 0xe, walk child array.

struct NiNode;
struct NiAVObject;

// src: PC_PDB_2019 0x141bbb8d0: recursive entry thunk
extern "C" void DAT_189bbb929(void* stream, NiAVObject* object);
struct NiAVObject
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* v04();
    char pad[0x108 - 8];
    volatile unsigned __int64 flags;
};

struct NiNode
{
    char pad[0x128];
    NiAVObject** children;
    char pad2[2];
    unsigned short count;
};

class NiStream
{
public:
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject);
};

void NiStream::SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject)
{
    unsigned __int64 flags = pkAVObject->flags;
    flags &= ~0x10ull;
    flags |= 0xeull;
    pkAVObject->flags = flags;
    NiNode* node = pkAVObject->v04();
    if (!node)
        return;
    for (unsigned int i = 0; i < node->count; ++i)
    {
        NiAVObject* child = node->children[i];
        if (child)
            SetSelectiveUpdateFlagsTTTFRecursive(child);
    }
}
}   // namespace ns_NiStream_SetSelectiveUpdateFlagsTTTFRecursive

// @f4 0x141bbb960
namespace ns_NiStream_LoadRTTIString {
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint32_t NiStream_LoadRTTIString(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->Invoke(arg2, value6);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint32_t value10 = outputValue1;
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value10) + arg2) = 0;
    return value10;
}
}   // namespace ns_NiStream_LoadRTTIString

// @f4 0x141bbc240
namespace ns_NiStream_RTTIError {
struct ErrorReporter {
    uint8_t unk000[0x4e8];
    uint32_t errorCode;
    char message[0x104];
};

void NiStream_RTTIError(ErrorReporter* reporter, const char* name)
{
    reporter->errorCode = 5;
    strcpy_s(reporter->message, 0x104, name);
    strcat_s(reporter->message, 0x104, ": cannot find create function.");
}
}   // namespace ns_NiStream_RTTIError

// @f4 0x141bbc290
namespace ns_NiStream_GetStringID {
extern uint64_t BSFixedString_QString(uint64_t);

uint32_t NiStream_GetStringID(int64_t argument1,int64_t *argument2)
{
  uint32_t value1;
  int64_t value2;
  int64_t *value3;
  uint32_t stringCount;
  int64_t stringHandle;

  value2 = BSFixedString_QString((uint64_t)(argument2));
  if (value2 != 0) {
    stringCount = *(uint32_t *)(argument1 + 0x38c);
    value1 = 0;
    if (stringCount != 0) {
      stringHandle = *argument2;
      value3 = *(int64_t **)(argument1 + 0x380);
      do {
        if (stringHandle == *value3) {
          return value1;
        }
        value1 = value1 + 1;
        value3 = value3 + 1;
      } while (value1 < stringCount);
    }
  }
  return 0xffffffff;
}
}   // namespace ns_NiStream_GetStringID

// @f4 0x141bbc2f0
namespace ns_NiStream_SaveFixedStringTable {
// src: PC_PDB_2019 0x141bbc2f0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class BSFixedString
{
public:
    const char* QString() const;
    unsigned int QLength() const;

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T>
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T>
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedStringTable();

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

void NiStream::SaveFixedStringTable()
{
    NiStreamSaveBinary(*m_pkOstr, m_kFixedStrings.GetSize());

    // Longest string in the table, so a loader can size one buffer for all of them.
    unsigned __int64 uiLongest = 0;
    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        unsigned __int64 uiLength = m_kFixedStrings.GetBase()[us].QLength();
        if (uiLength > uiLongest)
            uiLongest = uiLength;
    }
    unsigned int uiMaxLength = (unsigned int)uiLongest;
    NiStreamSaveBinary(*m_pkOstr, uiMaxLength);

    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        const BSFixedString& kString = m_kFixedStrings.GetAt(us);
        unsigned int uiLength = kString.QLength();
        const char* pcString = kString.QString();
        NiStreamSaveBinary(*m_pkOstr, uiLength);
        if (uiLength)
            m_pkOstr->Write(pcString, uiLength);
    }
}
}   // namespace ns_NiStream_SaveFixedStringTable

// @f4 0x141bbc580
namespace ns_NiStream_LoadObjectGroups {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(MemoryManager& manager, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.  src: RTTI (BSTSmallArrayHeapAllocator<32>)
class Unknown_Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[32];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A block of objects loaded together.  src: f4decomp_symbols.json (NiObjectGroup)
class NiObjectGroup {
public:
    NiObjectGroup(uint32_t size) throw();
};

static const size_t kNiObjectGroupSize = 0x20;

// A BSTSmallArray of object groups.  src: PC_PDB_2019 (BSTSmallArray<NiObjectGroup *,4>)
class Unknown_Groups {
public:
    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    NiObjectGroup** GetData() { return static_cast<NiObjectGroup**>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    void SetCapacity(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, GetCapacity(), count, sizeof(NiObjectGroup*));
    }

    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &allocator;
        return base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
    }

    void Add(NiObjectGroup* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            NiObjectGroup** slot = GetData() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// A stream of bytes.  src: PC_PDB_2019 NiBinaryStream
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual uint64_t DoRead(void* buffer, uint32_t bytes);

    void Read(void* buffer, uint32_t bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }

    uint64_t m_uiAbsoluteCurrentPos;
};

// A reader or writer of NIF files.  src: PC_PDB_2019 NiStream
class NiStream {
protected:
    void LoadObjectGroups();

public:
    char unk00[0x1d0];
    Unknown_Groups m_kGroups;
    char unk200[0x398 - 0x200];
    NiBinaryStream* m_pkIstr;
};

// Reads the sizes of the object groups and makes a group for each; group 0 stays empty.
// src: PC_PDB_2019 0x141bbc580
void NiStream::LoadObjectGroups()
{
    uint32_t uiNumGroups;
    m_pkIstr->Read(&uiNumGroups, 4);
    ++uiNumGroups;
    m_kGroups.SetCapacity(uiNumGroups);
    uint32_t index = m_kGroups.AddUninitialized();
    NiObjectGroup** slot = m_kGroups.GetData() + index;
    if (slot) {
        *slot = nullptr;
    }
    for (uint32_t i = 1; i < uiNumGroups; ++i) {
        uint32_t uiSize;
        m_pkIstr->Read(&uiSize, 4);
        m_kGroups.Add(new (Unknown_Allocate(MemoryManager_Instance_cbuffer, kNiObjectGroupSize)) NiObjectGroup(uiSize));
    }
}
}   // namespace ns_NiStream_LoadObjectGroups

// @f4 0x141bbc760
namespace ns_NiStream_SaveObjectGroups {
struct Cls {
    uint8_t unk00[0x1d0];
    uint32_t unk1d0;
    uint8_t unk1d4[4];
    void* unk1d8;
    uint8_t unk1e0[0x18];
    uint32_t unk1f8;
    uint8_t unk1fc[0x1a4];
    void* unk3a0;
};

extern "C" void NiStream_SaveObjectGroups(Cls* self)
{
    uint32_t eax = self->unk1f8;
    void* rbx = self->unk3a0;
    void* rdi = self;
    uint32_t local = eax - 1;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    uint64_t rax = reinterpret_cast<uint64_t(*)(void*, uint32_t*, uint32_t)>(vtbl[6])(rbx, &local, 4);
    uint32_t ebp = 1;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += rax;
    if (self->unk1f8 <= ebp) {
        return;
    }
    do {
        void* rax2;
        if (self->unk1d0 & 0x80000000U) {
            rax2 = &self->unk1d8;
        } else {
            rax2 = self->unk1d8;
        }
        void* rbx2 = self->unk3a0;
        uint32_t ecx = ebp;
        void* rdx = reinterpret_cast<void**>(rax2)[ecx];
        uint32_t eax3 = *reinterpret_cast<uint32_t*>(rdx);
        local = eax3;
        void** vtbl2 = *reinterpret_cast<void***>(rbx2);
        uint64_t rax4 = reinterpret_cast<uint64_t(*)(void*, uint32_t*, uint32_t)>(vtbl2[6])(rbx2, &local, 4);
        ++ebp;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx2) + 8) += rax4;
    } while (ebp < self->unk1f8);
}
}   // namespace ns_NiStream_SaveObjectGroups

// @f4 0x141bbca80
namespace ns_NiBinaryStreamSave_bool {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamSave_bool(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace ns_NiBinaryStreamSave_bool

// @f4 0x141bbcaa0
namespace ns_NiStreamSaveBinary_bool {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<bool>(NiStream& stream, bool& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace ns_NiStreamSaveBinary_bool

// @f4 0x141bbcae0
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_ctor {
// The vtable of BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>.
// src: symbol (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$0CA@@@@@6B@)
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

// Initialises the small-array allocator's size field.  src: reasoned name
extern "C" void BSTArrayBase_ctor(void* pField);

// Fills the array with uiCount default elements through the functor.
// src: reasoned name
extern "C" void BSTArrayBase_InitialReserve(void* pArray, void* pFunctor, uint32_t uiCount,
                              uint32_t uiItemSize);

// The array owner: the small-array size at +0 and the allocator at +0x28.
// src: reasoned name
struct ArrayOwner {
    uint32_t m_uiSize;   // +0x00
    char pad04[0x24];    // +0x04
    uint32_t m_uiAlloc;  // +0x28
};

// The 16-byte allocator functor handed to the fill routine.  src: reasoned name
struct AllocFunctor {
    void* m_pVtable;  // +0x00
    void* m_pOwner;   // +0x08
};

// Builds the array with uiCount elements and returns it.  src: reasoned name
ArrayOwner* BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_ctor(ArrayOwner* pArray, uint32_t uiCount)
{
    pArray->m_uiSize = 0x80000000;
    BSTArrayBase_ctor(&pArray->m_uiAlloc);

    AllocFunctor kFunctor;
    kFunctor.m_pVtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    kFunctor.m_pOwner = pArray;

    BSTArrayBase_InitialReserve(&pArray->m_uiAlloc, &kFunctor, uiCount, 8);
    return pArray;
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x141bbcb40
namespace ns_BSTSmallArray_NiObjectGroup_4_ctor {
struct Object;
struct Localm18;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x24];
	Member28_Object k28;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTSmallArray_NiObjectGroup_4_ctor(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k28);
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k28, &kLocalm18, (unsigned int)auiArg1, 8);
	return apThis;
}
}   // namespace ns_BSTSmallArray_NiObjectGroup_4_ctor

// @f4 0x141bbcbc0
namespace ns_NiTArray_ctor_NiStream {
uint64_t NiMalloc_uint64(uint64_t);

extern unsigned char NiTArray_vftable_NiStream[];

uint64_t NiTArray_ctor_NiStream(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiStream);
    *reinterpret_cast<uint16_t*>(arg1 + 0x16) = static_cast<uint16_t>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x12) = 0;
    if (!(static_cast<uint16_t>(arg2) == 0)) {
        const uint64_t callResult1 = NiMalloc_uint64((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) << 3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace ns_NiTArray_ctor_NiStream

// @f4 0x141bbcc10
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor {
uint64_t NiMalloc_uint64(uint64_t);

extern unsigned char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];

uint64_t NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        const uint64_t callResult1 = NiMalloc_uint64((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor

// @f4 0x141bbcc60
namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_ctor {
uint64_t NiTNewInterface_NiPointer_NiObject_Allocate(uint32_t);

extern unsigned char NiTLargeArray_vftable[];

uint64_t NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTLargeArray_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        const uint64_t callResult1 = NiTNewInterface_NiPointer_NiObject_Allocate(static_cast<uint32_t>(arg2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_ctor

// @f4 0x141bbccb0
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_ctor {
void* NiTNewInterface_BSFixedString_Allocate(uint32_t count); // allocates count fixed strings

class BSFixedString;
template <class T> class NiTNewInterface;

// src: RTTI
template <class T, class Alloc>
class NiTLargeArray
{
public:
    NiTLargeArray(uint32_t maxSize, uint32_t growBy);
    virtual ~NiTLargeArray();

    T*       base;    // 0x08
    uint32_t maxSize; // 0x10
    uint32_t size;    // 0x14
    uint32_t eSize;   // 0x18
    uint32_t growBy;  // 0x1C
};

// Constructor.
template <class T, class Alloc>
NiTLargeArray<T, Alloc>::NiTLargeArray(uint32_t m, uint32_t g) : maxSize(m), growBy(g)
{
    size = eSize = 0;
    if (maxSize > 0)
        base = static_cast<T*>(NiTNewInterface_BSFixedString_Allocate(maxSize));
    else
        base = NULL;
}

template NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::NiTLargeArray(uint32_t, uint32_t);
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_ctor

// @f4 0x141bbcd00
namespace ns_NiTLargeObjectArray_NiPointer_NiObject_ctor {
extern unsigned char NiTLargeArray_vftable[];
extern unsigned char NiTLargeObjectArray_NiPointer_NiObject_vftable[];

void* NiTNewInterface_NiPointer_NiObject_Allocate(uint32_t count);

struct LargeArray
{
    uint8_t* vtbl;
    void* items;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t count;
};

LargeArray* NiTLargeObjectArray_NiPointer_NiObject_ctor(LargeArray* object, uint32_t capacity, uint32_t count)
{
    object->vtbl = NiTLargeArray_vftable;
    object->capacity = capacity;
    object->count = count;
    object->unknown014 = 0;
    object->unknown018 = 0;
    if (capacity != 0)
        object->items = NiTNewInterface_NiPointer_NiObject_Allocate(capacity);
    else
        object->items = NULL;
    object->vtbl = NiTLargeObjectArray_NiPointer_NiObject_vftable;
    return object;
}
}   // namespace ns_NiTLargeObjectArray_NiPointer_NiObject_ctor

// @f4 0x141bbcd60
namespace ns_NiTLargeObjectArray_BSFixedString_ctor {
extern unsigned char NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable[];
extern unsigned char NiTLargeObjectArray_BSFixedString_vftable[];

void* NiTNewInterface_BSFixedString_Allocate(uint32_t count);

struct LargeArray
{
    uint8_t* vtbl;
    void* items;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t count;
};

LargeArray* NiTLargeObjectArray_BSFixedString_ctor(LargeArray* object, uint32_t capacity, uint32_t count)
{
    object->vtbl = NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;
    object->capacity = capacity;
    object->count = count;
    object->unknown014 = 0;
    object->unknown018 = 0;
    if (capacity != 0)
        object->items = NiTNewInterface_BSFixedString_Allocate(capacity);
    else
        object->items = NULL;
    object->vtbl = NiTLargeObjectArray_BSFixedString_vftable;
    return object;
}
}   // namespace ns_NiTLargeObjectArray_BSFixedString_ctor

// @f4 0x141bbcdc0
namespace ns_NiTLargePrimitiveArray_unsigned_int_ctor {
uint64_t NiMalloc_uint64(uint64_t);

extern unsigned char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];
extern unsigned char NiTLargePrimitiveArray_unsigned_int_vftable[];

uint64_t NiTLargePrimitiveArray_unsigned_int_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        const uint64_t callResult421 = NiMalloc_uint64((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult421;
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTLargePrimitiveArray_unsigned_int_vftable);
    return arg1;
}
}   // namespace ns_NiTLargePrimitiveArray_unsigned_int_ctor

// @f4 0x141bbce20
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_ushort;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_ushort;
    this->size = 0;

    void *table = NiMalloc_uint64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor

// @f4 0x141bbce70
namespace ns_NiTMapBase_ctor_NiObject {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_char_NiObject;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_NiObject(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_NiObject(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_char_NiObject;
    this->size = 0;

    void *table = NiMalloc_uint64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_NiObject

// @f4 0x141bbcec0
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_ctor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_NiObject_uint;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *Construct(unsigned int buckets_);
};

MapStub *MapStub::Construct(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_NiObject_uint;
    this->size = 0;

    void *table = NiMalloc_uint64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_ctor

// @f4 0x141bbcf10
namespace ns_NiTPointerMap_char_unsigned_short_ctor {
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDG@@6B@)
template <>
NiTPointerMap<const char*, unsigned short>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>(hashSize)
{
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_ctor

// @f4 0x141bbcf70
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_ctor {
class NiObject;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@)
template <>
NiTPointerMap<const char*, NiObject* (*)()>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiObject* (*)()>(hashSize)
{
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_ctor

// @f4 0x141bbcfd0
namespace ns_NiTPointerMap_NiObject_unsigned_int_ctor {
class NiObject;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@)
template <>
NiTPointerMap<const NiObject*, unsigned int>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const NiObject*, unsigned int>(hashSize)
{
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_ctor

// @f4 0x141bbd030
namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_ctor {
class NiStream;
class NiObject;

void* NiMalloc_uint64(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(NiMalloc_uint64(count * sizeof(T))); }
};

// src: RTTI
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned short maxSize, unsigned short growBy)
        : m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        if (m_usMaxSize > 0)
            m_pBase = Allocator::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual void* DeleteThis(unsigned int flags);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned short maxSize, unsigned short growBy);
};

typedef void (*NiStreamLoadFunction)(NiStream&, NiObject*);

template <>
NiTPrimitiveArray<NiStreamLoadFunction>::NiTPrimitiveArray(unsigned short maxSize, unsigned short growBy)
    : NiTArray<NiStreamLoadFunction, NiTMallocInterface<NiStreamLoadFunction> >(maxSize, growBy)
{
}
}   // namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_ctor

// @f4 0x141bbd090
namespace ns_NiTStringPointerMap_unsigned_short_ctor {
void* NiMalloc_uint64(uint32_t size);

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<unsigned short > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, unsigned short >, unsigned short > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<unsigned short >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, unsigned short >, unsigned short >(hashSize, copy)
{
}
}   // namespace ns_NiTStringPointerMap_unsigned_short_ctor

// @f4 0x141bbd100
namespace ns_NiTStringPointerMap_NiObject_cdecl_void_ctor {
void* NiMalloc_uint64(uint32_t size);

// src: RTTI
class NiObject;

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<NiObject* (*)() > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiObject* (*)() >, NiObject* (*)() > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<NiObject* (*)() >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiObject* (*)() >, NiObject* (*)() >(hashSize, copy)
{
}
}   // namespace ns_NiTStringPointerMap_NiObject_cdecl_void_ctor

// @f4 0x141bbd170
namespace ns_NiTStringTemplateMap_ctor_ushort {
void* NiMalloc_uint64(unsigned int size);

template <class TKEY>
class NiTPointerAllocator
{
};

template <class TALLOC, class TKEY, class TVAL>
class NiTMapBase
{
public:
    NiTMapBase(unsigned int hashSize)
    {
        m_hashSize = hashSize;
        m_count = 0;
        m_hashTable = static_cast<void**>(NiMalloc_uint64(sizeof(void*) * hashSize));
        memset(m_hashTable, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;   // 08
    void** m_hashTable;    // 10
    uint32_t m_count;      // 18
};

template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>
{
public:
    NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>(hashSize) {}
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT
{
public:
    NiTStringTemplateMap(unsigned int hashSize, bool copy);
    virtual ~NiTStringTemplateMap();

    bool m_copy;  // 20
};

// src: RTTI (vtables of NiTMapBase and NiTStringTemplateMap stored by this constructor)
template <class TPARENT, class TVAL>
NiTStringTemplateMap<TPARENT, TVAL>::NiTStringTemplateMap(unsigned int hashSize, bool copy) : TPARENT(hashSize)
{
    m_copy = copy;
}

template NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>::NiTStringTemplateMap(unsigned int hashSize, bool copy);
}   // namespace ns_NiTStringTemplateMap_ctor_ushort

// @f4 0x141bbd1e0
namespace ns_NiTStringTemplateMap_ctor_NiObject {
extern const void* const NiTMapBase_vftable_char_NiObject[];
extern const void* const NiTStringTemplateMap_vftable_NiObject[];
void* NiMalloc_uint64(uint32_t bytes);

struct FactoryMap
{
    const void* const* dispatch;
    uint32_t bucketCount;
    void* buckets;
    uint32_t size;
};

struct StringFactoryMap : FactoryMap
{
    bool copiesKeys;
};

StringFactoryMap* NiTStringTemplateMap_ctor(StringFactoryMap* map, uint32_t bucketCount, bool copiesKeys)
{
    map->bucketCount = bucketCount;
    map->size = 0;
    map->dispatch = NiTMapBase_vftable_char_NiObject;
    map->buckets = NiMalloc_uint64(bucketCount * static_cast<uint32_t>(sizeof(void*)));
    std::memset(map->buckets, 0, static_cast<size_t>(map->bucketCount) * sizeof(void*));
    map->dispatch = NiTStringTemplateMap_vftable_NiObject;
    map->copiesKeys = copiesKeys;
    return map;
}
}   // namespace ns_NiTStringTemplateMap_ctor_NiObject

// @f4 0x141bbd250
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x141bbd290
namespace ns_BSTSmallArray_NiObjectGroup_4_dtor {
// BSTSmallArray_NiObjectGroup_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_NiObjectGroup_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTSmallArray_NiObjectGroup_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_NiObjectGroup_4_dtor

// @f4 0x141bbd3d0
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_dtor {
uint64_t NiTMapBase_RemoveAll_ushort();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_ushort[];

uint64_t NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_ushort);
    NiTMapBase_RemoveAll_ushort();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_dtor

// @f4 0x141bbd400
namespace ns_NiTMapBase_dtor_NiObject {
uint64_t NiTMapBase_RemoveAll_char_NiObject();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_char_NiObject[];

uint64_t NiTMapBase_dtor_NiObject(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_char_NiObject);
    NiTMapBase_RemoveAll_char_NiObject();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_dtor_NiObject

// @f4 0x141bbd430
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_dtor {
uint64_t NiTMapBase_RemoveAll_NiObject_uint();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_NiObject_uint[];

uint64_t NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_NiObject_uint);
    NiTMapBase_RemoveAll_NiObject_uint();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_dtor

// @f4 0x141bbd460
namespace ns_NiTPointerMap_char_unsigned_short_dtor {
// NiTPointerMap<const char*, unsigned short> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_char_unsignedshort {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_char_unsigned_short_vftable[];
extern const void* const NiTMapBase_vftable_ushort[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_ushort(NiTPointerMap_char_unsignedshort* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTPointerMap<const char*, unsigned short> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_char_unsignedshort(NiTPointerMap_char_unsignedshort* map)
{
    map->vtable = NiTPointerMap_char_unsigned_short_vftable;
    NiTMapBase_RemoveAll_ushort(map);
    map->vtable = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_dtor

// @f4 0x141bbd4a0
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_dtor {
// ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@ (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct LocalNiTPointerMap {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_char_NiObject_cdecl_void_vftable[];
extern const void* const NiTMapBase_vftable_char_NiObject[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_char_NiObject(LocalNiTPointerMap* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@ (NiTMapBase destructor inlined)
void DestroyNiTPointerMap(LocalNiTPointerMap* map)
{
    map->vtable = NiTPointerMap_char_NiObject_cdecl_void_vftable;
    NiTMapBase_RemoveAll_char_NiObject(map);
    map->vtable = NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_dtor

// @f4 0x141bbd4e0
namespace ns_NiTPointerMap_NiObject_unsigned_int_dtor {
// NiTPointerMap<const NiObject*, unsigned int> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_NiObject_unsignedint {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_NiObject_unsigned_int_vftable[];
extern const void* const NiTMapBase_vftable_NiObject_uint[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_NiObject_uint(NiTPointerMap_NiObject_unsignedint* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTPointerMap<const NiObject*, unsigned int> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_NiObject_unsignedint(NiTPointerMap_NiObject_unsignedint* map)
{
    map->vtable = NiTPointerMap_NiObject_unsigned_int_vftable;
    NiTMapBase_RemoveAll_NiObject_uint(map);
    map->vtable = NiTMapBase_vftable_NiObject_uint;
    NiTMapBase_RemoveAll_NiObject_uint(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_dtor

// @f4 0x141bbd560
namespace ns_NiTStringTemplateMap_dtor_ushort {
struct StringMapNode
{
    StringMapNode* next;
    const char* key;
    uint16_t value;
};

struct StringMap
{
    const void* dispatch;
    uint32_t bucketCount;
    StringMapNode** buckets;
    uint32_t entryCount;
    uint32_t allocationState;
    bool ownsKeys;
};

extern const void* NiTStringTemplateMap_vftable_ushort[];
extern const void* NiTPointerMap_char_unsigned_short_vftable[];
extern const void* NiTMapBase_vftable_ushort[];

void NiFree_NiMemoryDefines(const void* storage);
void NiTMapBase_RemoveAll_ushort(StringMap* map);

void NiTStringTemplateMap_dtor_ushort(StringMap* map)
{
    map->dispatch = NiTStringTemplateMap_vftable_ushort;
    if (map->ownsKeys)
    {
        for (uint32_t bucket = 0; bucket < map->bucketCount; ++bucket)
        {
            StringMapNode* node = map->buckets[bucket];
            while (node)
            {
                const char* key = node->key;
                node = node->next;
                NiFree_NiMemoryDefines(key);
            }
        }
    }
    map->dispatch = NiTPointerMap_char_unsigned_short_vftable;
    NiTMapBase_RemoveAll_ushort(map);
    map->dispatch = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort(map);
    return NiFree_NiMemoryDefines(map->buckets);
}
}   // namespace ns_NiTStringTemplateMap_dtor_ushort

// @f4 0x141bbd600
namespace ns_NiTStringTemplateMap_dtor_NiObject {
extern "C" void NiFree_NiMemoryDefines(void* p);
extern "C" void NiTMapBase_RemoveAll_char_NiObject(void* self);
extern "C" void* NiTStringTemplateMap_vftable_NiObject;
extern "C" void* NiTPointerMap_char_NiObject_cdecl_void_vftable;
extern "C" void* NiTMapBase_vftable_char_NiObject;

struct Node {
    Node* next;
    void* unk08;
};

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    Node** unk10;
    uint8_t unk18[8];
    uint8_t unk20;
};

extern "C" void NiTStringTemplateMap_dtor_NiObject(Cls* self)
{
    self->vtable = &NiTStringTemplateMap_vftable_NiObject;
    if (self->unk20 != 0) {
        uint32_t i = 0;
        if (self->unk08 > 0) {
            do {
                Node* node = self->unk10[i];
                while (node != nullptr) {
                    void* p = node->unk08;
                    node = node->next;
                    NiFree_NiMemoryDefines(p);
                }
                ++i;
            } while (i < self->unk08);
        }
    }
    self->vtable = &NiTPointerMap_char_NiObject_cdecl_void_vftable;
    NiTMapBase_RemoveAll_char_NiObject(self);
    self->vtable = &NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(self);
    NiFree_NiMemoryDefines(self->unk10);
}
}   // namespace ns_NiTStringTemplateMap_dtor_NiObject

// @f4 0x141bbd710
namespace ns_NiTArray_scalar_deleting_dtor_NiStream {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiStream;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_NiStream(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiStream;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiStream

// @f4 0x141bbd780
namespace ns_NiTLargeArray_scalar_deleting_dtor_NiTMallocInterface {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeArray_scalar_deleting_dtor_NiTMallocInterface(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeArray_scalar_deleting_dtor_NiTMallocInterface

// @f4 0x141bbd7f0
namespace ns_NiTLargeArray_scalar_deleting_dtor_NiPointer {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiObject_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeArray_scalar_deleting_dtor_NiPointer(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_vftable;
    NiTNewInterface_NiPointer_NiObject_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeArray_scalar_deleting_dtor_NiPointer

// @f4 0x141bbd860
namespace ns_NiTLargeArray_scalar_deleting_dtor_BSFixedString {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_BSFixedString_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeArray_scalar_deleting_dtor_BSFixedString(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;
    NiTNewInterface_BSFixedString_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeArray_scalar_deleting_dtor_BSFixedString

// @f4 0x141bbd8d0
namespace ns_NiTLargeObjectArray_NiPointer_NiObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiObject_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeObjectArray_NiPointer_NiObject_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_vftable;
    NiTNewInterface_NiPointer_NiObject_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeObjectArray_NiPointer_NiObject_scalar_deleting_dtor

// @f4 0x141bbd940
namespace ns_NiTLargeObjectArray_BSFixedString_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_BSFixedString_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeObjectArray_BSFixedString_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;
    NiTNewInterface_BSFixedString_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeObjectArray_BSFixedString_scalar_deleting_dtor

// @f4 0x141bbd9b0
namespace ns_NiTLargePrimitiveArray_unsigned_int_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargePrimitiveArray_unsigned_int_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargePrimitiveArray_unsigned_int_scalar_deleting_dtor

// @f4 0x141bbda20
namespace ns_NiTMapBase_scalar_deleting_dtor_ushort {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* NiTMapBase_vftable_ushort[]; // ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBDG@@6B@

void NiFree_NiMemoryDefines(void* block) throw(); // NiFree

// src: RTTI (NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>)
struct LocalNiTMapBase
{
    LocalNiTMapBase* NiTMapBase_scalar_deleting_dtor_ushort(uint32_t flags);
    void                  NiTMapBase_RemoveAll_ushort() throw(); // RemoveAll

    void**   vtable;    // 0x00
    uint32_t hashSize;  // 0x08
    void**   hashTable; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: empties the map, frees the table and the block when asked.
LocalNiTMapBase* LocalNiTMapBase::NiTMapBase_scalar_deleting_dtor_ushort(uint32_t flags)
{
    vtable = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort();
    NiFree_NiMemoryDefines(hashTable);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_ushort

// @f4 0x141bbda90
namespace ns_NiTMapBase_scalar_deleting_dtor_char_NiObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_char_NiObject[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_char_NiObject(Object*, int);

void* NiTMapBase_scalar_deleting_dtor_char_NiObject(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(apArg1, apArg2);
    NiFree_NiMemoryDefines(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_char_NiObject

// @f4 0x141bbdb00
namespace ns_NiTMapBase_scalar_deleting_dtor_NiTPointerAllocator_NiObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_NiObject_uint[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_NiObject_uint(Object*, int);

void* NiTMapBase_scalar_deleting_dtor_NiTPointerAllocator_NiObject(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiTMapBase_vftable_NiObject_uint;
    NiTMapBase_RemoveAll_NiObject_uint(apArg1, apArg2);
    NiFree_NiMemoryDefines(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_NiTPointerAllocator_NiObject

// @f4 0x141bbdb70
namespace ns_NiTPointerMap_char_unsigned_short_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_ushort[];
extern unsigned char NiTPointerMap_char_unsigned_short_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_ushort(void*);

void* NiTPointerMap_char_unsigned_short_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiTPointerMap_char_unsigned_short_vftable;
    NiTMapBase_RemoveAll_ushort(apArg1);
    apArg1->m0 = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort(apArg1);
    NiFree_NiMemoryDefines(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_scalar_deleting_dtor

// @f4 0x141bbdbf0
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_char_NiObject[];
extern unsigned char NiTPointerMap_char_NiObject_cdecl_void_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_char_NiObject(void*);

void* NiTPointerMap_char_NiObject_cdecl_void_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiTPointerMap_char_NiObject_cdecl_void_vftable;
    NiTMapBase_RemoveAll_char_NiObject(apArg1);
    apArg1->m0 = NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(apArg1);
    NiFree_NiMemoryDefines(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_scalar_deleting_dtor

// @f4 0x141bbdc70
namespace ns_NiTPointerMap_NiObject_unsigned_int_scalar_deleting_dtor {
// src: RTTI (??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@) — deleting destructor of
// the NiTPointerMap<const NiObject*,unsigned int> template instance.

extern "C" char NiTPointerMap_NiObject_unsigned_int_vftable[];  // ??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@
extern "C" char NiTMapBase_vftable_NiObject_uint[];  // ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@

extern "C" void NiTMapBase_RemoveAll_NiObject_uint(void* self);
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* mode);
void NiFree(void* block);

extern "C" char MemoryManager_Instance_cbuffer[];   // the global memory manager
extern "C" int32_t MemoryManager_Instance_uiinitFence;  // memory mode

struct NiTMap
{
    void* m_pVtable;      // 0x00
    uint32_t m_uBuckets;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    void* m_pData;        // 0x10
};

void* NiTPointerMap_NiObject_unsigned_int_scalar_deleting_dtor(NiTMap* self, unsigned int flags)
{
    *(char**)self = NiTPointerMap_NiObject_unsigned_int_vftable;
    NiTMapBase_RemoveAll_NiObject_uint(self);
    *(char**)self = NiTMapBase_vftable_NiObject_uint;
    NiTMapBase_RemoveAll_NiObject_uint(self);
    NiFree(self->m_pData);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_scalar_deleting_dtor

// @f4 0x141bbdcf0
namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiStream;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_void_cdecl_NiStream_NiObject_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiStream;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_scalar_deleting_dtor

// @f4 0x141bbdd60
namespace ns_NiTStringPointerMap_unsigned_short_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T> class NiTStringPointerMap;

void NiTStringTemplateMap_dtor_ushort(NiTStringPointerMap<unsigned short>* object);  // NiTStringPointerMap<unsigned short>'s destructor

// src: RTTI (slot 0 of NiTStringPointerMap<unsigned short>'s vtable, .?AV?$NiTStringPointerMap@G@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringPointerMap<unsigned short>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_ushort(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringPointerMap_unsigned_short_scalar_deleting_dtor

// @f4 0x141bbddc0
namespace ns_NiTStringPointerMap_NiObject_cdecl_void_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiObject;

template <class T> class NiTStringPointerMap;

void NiTStringTemplateMap_dtor_NiObject(NiTStringPointerMap<NiObject* (*)()>* object);  // NiTStringPointerMap<NiObject* (*)()>'s destructor

// src: RTTI (slot 0 of NiTStringPointerMap<NiObject* (*)()>'s vtable, .?AV?$NiTStringPointerMap@P6APEAVNiObject@@XZ@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringPointerMap<NiObject* (*)()>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_NiObject(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringPointerMap_NiObject_cdecl_void_scalar_deleting_dtor

// @f4 0x141bbde20
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_ushort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T0, class T1> class NiTPointerMap;

template <class T0, class T1> class NiTStringTemplateMap;

void NiTStringTemplateMap_dtor_ushort(NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>* object);  // NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>'s destructor

// src: RTTI (slot 0 of NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>'s vtable, .?AV?$NiTStringTemplateMap@V?$NiTPointerMap@PEBDG@@G@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_ushort(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_ushort

// @f4 0x141bbde80
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiObject;

template <class T0, class T1> class NiTPointerMap;

template <class T0, class T1> class NiTStringTemplateMap;

void NiTStringTemplateMap_dtor_NiObject(NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>* object);  // NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>'s destructor

// src: RTTI (slot 0 of NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>'s vtable, .?AV?$NiTStringTemplateMap@V?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@P6APEAVNiObject@@XZ@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_NiObject(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiObject

// @f4 0x141bbdee0
namespace ns_NiStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiStream;

void NiStream_dtor(NiStream* object);  // NiStream's destructor

// src: RTTI (slot 0 of NiStream's vtable, .?AVNiStream@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStream* object, unsigned int flags)
{
    NiStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiStream_scalar_deleting_dtor

// @f4 0x141bbdf50
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct Array {
    uint32_t m_o0;
    uint32_t m_o4;
    union {
        uint64_t* m_o8;
        uint64_t m_inline[4];
    };
    uint32_t m_o28;
};

uint32_t BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream(Array* self, const uint64_t* item) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o28, &functor, self->m_o0 & 0x7FFFFFFF, 8);
    uint64_t* data = (self->m_o0 & 0x80000000) ? self->m_inline : self->m_o8;
    uint64_t* elem = &data[idx];
    if (elem) {
        *elem = *item;
    }
    return idx;
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream

// @f4 0x141bbdfc0
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream_2 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream_2(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream_2

// @f4 0x141bbe040
namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_Add {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	char pad18[0x4];
	unsigned int u1c;
};

void NiTLargeArray_SetSize(Object*, unsigned int);
void NiTLargeArray_SetAt(Object*, unsigned int, unsigned __int64);

unsigned int NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_Add(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = apThis->u14;
	if (v0 >= apThis->u10)
	{
	NiTLargeArray_SetSize(apThis, apThis->u1c + v0);
	}
	NiTLargeArray_SetAt(apThis, v0, auiArg1);
	return v0;
}
}   // namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_Add

// @f4 0x141bbe090
namespace ns_NiTArray_AddFirstEmpty_NiStream {
// NiTArray_AddFirstEmpty_NiStream: puts a non-null element into the first empty slot of a Gamebryo array and returns its index (or
// 0xFFFFFFFF for a null element). With no empty slot below the used end, it is stored at the end, after the block
// grows by the growth size when it is full; the count of non-null elements follows every store. The array is a
// private stand-in with CommonLibF4's names (NiTArray.h) until include/ has it.

// src: CommonLibF4 NiTArray.h
class NiTArray
{
public:
    virtual ~NiTArray();

    uint32_t NiTArray_AddFirstEmpty_NiStream(void* const& element);
    void NiTArray_SetSize_NiStream(uint32_t capacity);   // gives the block a new capacity

    void Store(uint32_t index, void* const& element)
    {
        if (index >= _freeIdx)
        {
            _freeIdx = static_cast<uint16_t>(index + 1);
            if (element)
                ++_size;
        }
        else if (element)
        {
            if (!_data[index])
                ++_size;
        }
        else if (_data[index])
        {
            --_size;
        }
        _data[index] = element;
    }

    uint32_t StoreGrowing(uint32_t index, void* const& element)
    {
        if (index >= _capacity)
            NiTArray_SetSize_NiStream(index + _growthSize);
        Store(index, element);
        return index;
    }

    void** _data;
    uint16_t _capacity;
    uint16_t _freeIdx;
    uint16_t _size;
    uint16_t _growthSize;
};

uint32_t NiTArray::NiTArray_AddFirstEmpty_NiStream(void* const& element)
{
    if (!element)
        return 0xFFFFFFFF;
    for (uint16_t i = 0; i < _freeIdx; ++i)
    {
        if (!_data[i])
        {
            _data[i] = element;
            ++_size;
            return i;
        }
    }
    return StoreGrowing(_freeIdx, element);
}
}   // namespace ns_NiTArray_AddFirstEmpty_NiStream

// @f4 0x141bbe180
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty {
// NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty: NiTArray<BSFixedString>::AddFirstEmpty: an empty string is rejected (-1);
// otherwise the string goes into the first empty slot, or is appended (growing by the grow-by
// amount when full). Returns the slot index.

struct FixedName
{
    ~FixedName() throw() { BSFixedString_dtor(); }

    FixedName* BSFixedString_ctor_char(const char* a_text) throw();
    void BSFixedString_dtor() throw();
    void BSFixedString_operator_assign(const FixedName& a_other) throw();

    void* data;
};

inline bool IsEmptyName(const FixedName& a_name)
{
    FixedName empty;
    return a_name.data == empty.BSFixedString_ctor_char(0)->data;
}

class FixedNameArray
{
public:
    virtual void Unk_00();

    unsigned int NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(const FixedName& a_name);
    void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(unsigned int a_size) throw();
    void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(unsigned int a_index, const FixedName& a_name) throw();

    FixedName* data;
    unsigned int capacity;
    unsigned int size;
    unsigned int used;
    unsigned int growBy;
};

unsigned int FixedNameArray::NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(const FixedName& a_name)
{
    if (IsEmptyName(a_name)) {
        return 0xffffffff;
    }
    unsigned int i;
    for (i = 0; i < size; ++i) {
        bool isEmpty;
        {
            FixedName empty;
            FixedName* emptyName = empty.BSFixedString_ctor_char(0);
            isEmpty = data[i].data == emptyName->data;
        }
        if (isEmpty) {
            data[i].BSFixedString_operator_assign(a_name);
            ++used;
            return i;
        }
    }
    i = size;
    if (i >= capacity) {
        NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(growBy + i);
    }
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(i, a_name);
    return i;
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty

// @f4 0x141bbe260
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32>>::AddUninitialized(void) (0x1401eccb0); the declarations below are named after that copy's types.

struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>
struct NiPointerNiAVObjectArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    uint32_t BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArraySmall32::BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x141bbe350
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Clear {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Clear(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x141bbe390
namespace ns_NiTMapBase_ClearValue_ushort {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_ushort()
{
}
}   // namespace ns_NiTMapBase_ClearValue_ushort

// @f4 0x141bbe3a0
namespace ns_NiTMapBase_ClearValue_char_NiObject {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_char_NiObject()
{
}
}   // namespace ns_NiTMapBase_ClearValue_char_NiObject

// @f4 0x141bbe3b0
namespace ns_NiTMapBase_ClearValue_NiObject_uint {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_NiObject_uint()
{
}
}   // namespace ns_NiTMapBase_ClearValue_NiObject_uint

// @f4 0x141bbe3c0
namespace ns_NiTStringTemplateMap_ClearValue_ushort {
struct Object
{
    uint8_t unknown000[0x20];
    uint8_t flag;
};

struct Source
{
    uint8_t unknown000[8];
    void* pointer;
};

void NiFree(void* pointer);

void NiTStringTemplateMap_ClearValue_ushort(Object* object, Source* source)
{
    if (object->flag != 0)
        NiFree(source->pointer);
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_ushort

// @f4 0x141bbe3e0
namespace ns_NiTStringTemplateMap_ClearValue_NiObject {
// NiStream keeps a registry that maps every NiObject class name to the factory that
// constructs instances of it. The map is a NiTStringTemplateMap: a string-keyed hash map
// that owns its keys, so ClearValue (vtable slot 4) releases an entry's key string.
// src: PDB 1.10.155 (NiStream.obj)
class NiObject;

// The registered factory: creates one NiObject instance.  // src: reasoned
typedef NiObject* (*NiObjectCreator)();

// One hash-bucket entry.  // src: PDB 1.10.155 (member names)
template <class Key, class Value>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    Key m_key;
    Value m_val;
};

// Tag base of the block allocator the map's items come from.  // src: PDB 1.10.155
struct BSPointerAllocator
{
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

// The string-keyed hash map.  // src: PDB 1.10.155 (member and slot names)
template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    // Carries the live-item count next to the allocator state.  // src: PDB 1.10.155
    struct AntiBloatAllocator : Allocator
    {
        unsigned int m_uiCount;
    };

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;
    virtual void SetValue(NiTMapItem<Key, Value>* pkItem, Key key, Value val);
    virtual void ClearValue(NiTMapItem<Key, Value>* pkItem);
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* pkItem);

    unsigned int m_uiHashSize;
    NiTMapItem<Key, Value>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

template <class Key, class Value>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>
{
};

template <class Map, class Value>
class NiTStringTemplateMap : public Map
{
public:
    // Slot 4 of the vtable: ClearValue. The map owns its key copies, so releasing an
    // entry frees the key string.  // src: PDB 1.10.155
    void NiTStringTemplateMap_ClearValue_NiObject(NiTMapItem<const char*, Value>* pkItem);
    bool m_bCopy;
};

// Releases a block back to the NetImmerse allocator.  // src: PDB 1.10.155 (_NiFree)
void NiFree_NiMemoryDefines(void* pMem);

void NiTStringTemplateMap<NiTPointerMap<const char*, NiObjectCreator>, NiObjectCreator>::NiTStringTemplateMap_ClearValue_NiObject(
    NiTMapItem<const char*, NiObjectCreator>* pkItem)
{
    if (m_bCopy)
        NiFree_NiMemoryDefines((void*)pkItem->m_key);
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_NiObject

// @f4 0x141bbe400
namespace ns_NiTMallocInterface_void_cdecl_NiStream_NiObject_Deallocate {
void NiFree_NiMemoryDefines();

void NiTMallocInterface_void_cdecl_NiStream_NiObject_Deallocate(void)
{
    NiFree_NiMemoryDefines();
    return;
}
}   // namespace ns_NiTMallocInterface_void_cdecl_NiStream_NiObject_Deallocate

// @f4 0x141bbe410
namespace ns_NiTNewInterface_BSFixedString_Deallocate {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();
    const char* data;
};

inline void Free_141bbe410(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void NiTNewInterface_BSFixedString_Deallocate(BSFixedString_dtor_* array)
{
    if (array)
    {
        int* block = (int*)array - 2;
        int i = *block;
        BSFixedString_dtor_* p = array + i;
        for (--i; i >= 0; --i)
        {
            --p;
            p->~BSFixedString_dtor_();
        }
        Free_141bbe410(block);
    }
}
}   // namespace ns_NiTNewInterface_BSFixedString_Deallocate

// @f4 0x141bbe4a0
namespace ns_NiTPointerMap_char_unsigned_short_DeleteItem {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_char_unsigned_short_DeleteItem(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_DeleteItem

// @f4 0x141bbe4b0
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_DeleteItem {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_char_NiObject_cdecl_void_DeleteItem(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_DeleteItem

// @f4 0x141bbe4d0
namespace ns_NiTPointerMap_NiObject_unsigned_int_DeleteItem {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_NiObject_unsigned_int_DeleteItem(unsigned __int64 auiArg0, Arg1* apArg1)
{
	apArg1->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_DeleteItem

// @f4 0x141bbe4e0
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_DestructItems {
// Empty stub.
void BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_DestructItems()
{
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_DestructItems

// @f4 0x141bbe4f0
namespace ns_NiTLargeArray_GetAllocatedSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int NiTLargeArray_GetAllocatedSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace ns_NiTLargeArray_GetAllocatedSize

// @f4 0x141bbe500
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt {
// Reasoned: element i of the 32-bit array at 0x08.
struct BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt_Array
{
    uint32_t* BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt(uint32_t index);

    uint64_t  unk00;
    uint32_t* data; // 0x08
};

uint32_t* BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt_Array::BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt(uint32_t index)
{
    return &data[index];
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt

// @f4 0x141bbe510
namespace ns_NiTArray_GetAt {
void** NiTArray_GetAt(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace ns_NiTArray_GetAt

// @f4 0x141bbe520
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt {
// Reasoned: element i of the 32-bit array at 0x08.
struct NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt_Array
{
    uint32_t* NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt(uint32_t index);

    uint64_t  unk00;
    uint32_t* data; // 0x08
};

uint32_t* NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt_Array::NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt(uint32_t index)
{
    return &data[index];
}
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt

// @f4 0x141bbe530
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_GetAt {
void** NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_GetAt(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_GetAt

// @f4 0x141bbe540
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_GetAt {
struct Cls_141bbe540 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

struct Node_141bbe540 {
    Node_141bbe540* next;
    void* unk08;
    uint16_t unk10;
};

extern "C" bool NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_GetAt(Cls_141bbe540* self, void* key, uint16_t* out)
{
    uint32_t idx = reinterpret_cast<uint32_t(*)(Cls_141bbe540*)>(self->vtable[1])(self);
    Node_141bbe540* node = static_cast<Node_141bbe540*>(self->buckets[idx]);
    if (node != nullptr) {
        do {
            bool match = reinterpret_cast<bool(*)(Cls_141bbe540*, void*, void*)>(self->vtable[2])(self, key, node->unk08);
            if (match) {
                *out = node->unk10;
                return true;
            }
            node = node->next;
        } while (node != nullptr);
    }
    return false;
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_GetAt

// @f4 0x141bbe5c0
namespace ns_NiTMapBase_GetAt_char_NiObject {
// Gamebryo NiTMapBase (src: Gamebryo SDK virtual order and layout).
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    struct NiTMapItem
    {
        NiTMapItem* m_pkNext;   // 0x00
        TKEY m_key;             // 0x08
        TVAL m_val;             // 0x10
    };

    virtual ~NiTMapBase();
    virtual uint32_t KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const;

    uint32_t m_uiHashSize;          // 0x08
    NiTMapItem** m_ppkHashTable;    // 0x10
};

// Key and value types are assumed (both pointer-sized here).
class NiObject;

template <>
bool NiTMapBase<const char*, NiObject*>::GetAt(const char* key, NiObject*& val) const
{
    uint32_t uiIndex = KeyToHashIndex(key);
    NiTMapItem* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_char_NiObject

// @f4 0x141bbe640
namespace ns_NiTMapBase_GetAt_NiTPointerAllocator_NiObject {
// One node in a hash bucket's chain.  src: reasoned name
struct HashNode
{
    HashNode* next;    // 0x00
    const void* key;   // 0x08
    uint32_t value;    // 0x10
};

// A chained hash table whose hash and key comparison are virtual.  src: reasoned name
struct HashTable
{
    virtual void Unknown00() = 0;
    virtual uint32_t GetBucket(const void* key) = 0;
    virtual bool CompareKeys(const void* lhs, const void* rhs) = 0;

    unsigned char unknown08[8];  // 0x08
    HashNode** buckets;          // 0x10
};

// Looks up a key and copies its value to the output, returning whether it was found.
// src: reasoned name
bool NiTMapBase_GetAt_NiObject(HashTable* self, const void* key, uint32_t* value)
{
    uint32_t bucket = self->GetBucket(key);
    HashNode* node = self->buckets[bucket];
    while (node)
    {
        if (self->CompareKeys(key, node->key))
        {
            *value = node->value;
            return true;
        }
        node = node->next;
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_NiTPointerAllocator_NiObject

// @f4 0x141bbe720
namespace ns_NiTMapBase_GetNext_ushort {
template <class T>
class NiTPointerAllocator
{
};

template <class TKey, class TVal>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVal m_val;
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int HashFunction(TKey key) const;

    void GetNext(void*& pos, TKey& key, TVal& val) const;

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHashTable;
};

// src: PC_PDB_2019 0x141bbe720
template <>
void NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>::GetNext(
    void*& pos, const char*& key, unsigned short& val) const
{
    NiTMapItem<const char*, unsigned short>* item =
        static_cast<NiTMapItem<const char*, unsigned short>*>(pos);

    key = item->m_key;
    val = item->m_val;

    if (item->m_pkNext)
    {
        pos = item->m_pkNext;
        return;
    }

    unsigned int index = HashFunction(item->m_key);
    for (++index; index < m_uiHashSize; ++index)
    {
        item = m_ppkHashTable[index];
        if (item)
        {
            pos = item;
            return;
        }
    }

    pos = nullptr;
}
}   // namespace ns_NiTMapBase_GetNext_ushort

// @f4 0x141bbe850
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTSmallArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141bbe850 {
    BSTSmallArrayHeapAllocator<0x20> allocator;  // 00
    BSTArrayBase base;                // 28

    bool BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141bbe850::BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve

// @f4 0x141bbe890
namespace ns_NiTMapBase_IsKeysEqual_ushort {
bool NiTMapBase_IsKeysEqual_ushort(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_ushort

// @f4 0x141bbe8a0
namespace ns_NiTMapBase_IsKeysEqual_char_NiObject {
bool NiTMapBase_IsKeysEqual_char_NiObject(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_char_NiObject

// @f4 0x141bbe8b0
namespace ns_NiTMapBase_IsKeysEqual_NiObject_uint {
bool NiTMapBase_IsKeysEqual_NiObject_uint(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_NiObject_uint

// @f4 0x141bbe8c0
namespace ns_NiTStringTemplateMap_IsKeysEqual_ushort {
bool NiTStringTemplateMap_IsKeysEqual_ushort(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace ns_NiTStringTemplateMap_IsKeysEqual_ushort

// @f4 0x141bbe8e0
namespace ns_NiTStringTemplateMap_IsKeysEqual_NiObject {
bool NiTStringTemplateMap_IsKeysEqual_NiObject(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace ns_NiTStringTemplateMap_IsKeysEqual_NiObject

// @f4 0x141bbe900
namespace ns_NiTMapBase_KeyToHashIndex_ushort {
unsigned int NiTMapBase_KeyToHashIndex_ushort(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_ushort

// @f4 0x141bbe910
namespace ns_NiTMapBase_KeyToHashIndex_char_NiObject {
unsigned int NiTMapBase_KeyToHashIndex_char_NiObject(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_char_NiObject

// @f4 0x141bbe920
namespace ns_NiTMapBase_KeyToHashIndex_NiObject_uint {
unsigned int NiTMapBase_KeyToHashIndex_NiObject_uint(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_NiObject_uint

// @f4 0x141bbe930
namespace ns_NiTStringTemplateMap_KeyToHashIndex_ushort {
unsigned int NiTStringTemplateMap_KeyToHashIndex_ushort(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace ns_NiTStringTemplateMap_KeyToHashIndex_ushort

// @f4 0x141bbe960
namespace ns_NiTStringTemplateMap_KeyToHashIndex_NiObject {
unsigned int NiTStringTemplateMap_KeyToHashIndex_NiObject(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace ns_NiTStringTemplateMap_KeyToHashIndex_NiObject

// @f4 0x141bbe990
namespace ns_NiTPointerMap_char_unsigned_short_NewItem {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_char_unsigned_short_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_NewItem

// @f4 0x141bbe9a0
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_NewItem {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_char_NiObject_cdecl_void_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_NewItem

// @f4 0x141bbe9b0
namespace ns_NiTPointerMap_NiObject_unsigned_int_NewItem {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_NiObject_unsigned_int_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_NewItem

// @f4 0x141bbe9c0
namespace ns_ITextureDB_QInstance {
extern void* ITextureDB_pHandler;

void* ITextureDB_QInstance()
{
    return ITextureDB_pHandler;
}
}   // namespace ns_ITextureDB_QInstance

// @f4 0x141bbe9d0
namespace ns_BSTSmartPointerAutoPtr_NiBinaryStream_Release {
class BSTSmartPointerAutoPtr_NiBinaryStream_Release_Object
{
public:
    virtual void DeleteThis(int32_t flags); // 0x00
};

// Reasoned: deletes the object, if any.
void BSTSmartPointerAutoPtr_NiBinaryStream_Release(BSTSmartPointerAutoPtr_NiBinaryStream_Release_Object* object)
{
    if (object)
        object->DeleteThis(1);
}
}   // namespace ns_BSTSmartPointerAutoPtr_NiBinaryStream_Release

// @f4 0x141bbe9f0
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_RemoveAll {
struct Container
{
    uint8_t unknown000[0x8];
    uint32_t* data;
    uint8_t unknown010[0x4];
    uint32_t count;
    uint32_t unknown018;
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_RemoveAll(Container* object)
{
    for (uint32_t i = 0; i < object->count; ++i)
        object->data[i] = 0;
    object->count = 0;
    object->unknown018 = 0;
}
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_RemoveAll

// @f4 0x141bbea20
namespace ns_NiTLargeArray_RemoveAll {
struct RefObject_141bbea20 {
    virtual void unk00();
    virtual void release();
    long refCount;
};

struct ArrayContainer_141bbea20 {
    uint64_t unk00;
    RefObject_141bbea20** items;
    uint32_t unk10;
    uint32_t count;
    uint32_t unk18;
};

void NiTLargeArray_RemoveAll(ArrayContainer_141bbea20* container)
{
    for (uint32_t i = 0; i < container->count; ++i) {
        RefObject_141bbea20* object = container->items[i];
        if (object != 0) {
            container->items[i] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->release();
        }
    }
    container->count = 0;
    container->unk18 = 0;
}
}   // namespace ns_NiTLargeArray_RemoveAll

// @f4 0x141bbeb10
namespace ns_NiTMapBase_RemoveAll_ushort {
// NiTMapBase_RemoveAll_ushort: empties a Gamebryo hash map: unlinks every item of every bucket, letting the map clear its value
// (clear_value) and free it (free_value), and sets the count to 0. The map is a private stand-in after CommonLibF4
// NiTMapBase.h (layout and virtual slots) until include/ has it.

// src: CommonLibF4 NiTMapBase.h (NiTMapItem)
struct NiTMapItem
{
    NiTMapItem* next;
    void* first;
    void* second;
};

// src: CommonLibF4 NiTMapBase.h
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    void NiTMapBase_RemoveAll_ushort();

protected:
    virtual uint32_t hash_function(void* key) const;
    virtual bool key_eq(void* left, void* right) const;
    virtual void assign_value(NiTMapItem* value, void* key, void* mapped);
    virtual void clear_value(NiTMapItem* value);
    virtual NiTMapItem* malloc_value() = 0;
    virtual void free_value(NiTMapItem* value) = 0;

    uint32_t _capacity;
    NiTMapItem** _data;
    uint32_t _size;
};

void NiTMapBase::NiTMapBase_RemoveAll_ushort()
{
    for (uint32_t i = 0; i < _capacity; ++i)
    {
        while (_data[i])
        {
            NiTMapItem* item = _data[i];
            _data[i] = item->next;
            clear_value(item);
            free_value(item);
        }
    }
    _size = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_ushort

// @f4 0x141bbebc0
namespace ns_NiTMapBase_RemoveAll_char_NiObject {
struct HashChainNode { HashChainNode* next; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearResourceHashChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 8); ++index) {
        while ((*reinterpret_cast<HashChainNode***>(state + 0x10))[index]) {
            HashChainNode** buckets = *reinterpret_cast<HashChainNode***>(state + 0x10);
            HashChainNode* node = buckets[index];
            buckets[index] = node->next;
            typedef void (*DisposeNode)(void*, HashChainNode*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, node);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, node);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_char_NiObject

// @f4 0x141bbec70
namespace ns_NiTMapBase_RemoveAll_NiObject_uint {
struct HashChainNode { HashChainNode* next; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearResourceBucketChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 8); ++index) {
        while ((*reinterpret_cast<HashChainNode***>(state + 0x10))[index]) {
            HashChainNode** buckets = *reinterpret_cast<HashChainNode***>(state + 0x10);
            HashChainNode* node = buckets[index];
            buckets[index] = node->next;
            typedef void (*DisposeNode)(void*, HashChainNode*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, node);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, node);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_NiObject_uint

// @f4 0x141bbed70
namespace ns_NiTLargeArray_RemoveAt {
inline uint32_t decref_18(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

uint8_t * NiTLargeArray_RemoveAt(uint8_t *self, uint8_t *a1,uint32_t a2)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    int64_t *v4;

    if (a2 >= *(uint32_t *)(self + 0x14)) {
        *(uint64_t *)a1 = 0;
        return a1;
    }
    v2 = *(int64_t **)((uint64_t)a2 * 8 + *(int64_t *)(self + 8));
    if (v2 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v2 + 1));
    }
    v4 = (int64_t *)(*(int64_t *)(self + 8) + (uint64_t)a2 * 8);
    v3 = (int64_t *)*v4;
    if (v3 != (int64_t *)0x0) {
        *v4 = 0;
        v1 = v3 + 1;
        decref_18(v1, v3, v4);
    }
    if (v2 != (int64_t *)0x0) {
        *(int *)(self + 0x18) = *(int *)(self + 0x18) + -1;
    }
    if (a2 == *(int *)(self + 0x14) - 1U) {
        *(uint32_t *)(self + 0x14) = *(int *)(self + 0x14) - 1U;
    }
    *(int64_t **)a1 = v2;
    if (v2 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v2 + 1));
    }
    *(int64_t **)a1 = v2;
    if (v2 != (int64_t *)0x0) {
        v3 = v2 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
            (*(void (**)(int64_t *))(*v2 + 8))(v2);
        }
    }
    return a1;
}
}   // namespace ns_NiTLargeArray_RemoveAt

// @f4 0x141bbee30
namespace ns_NiTMapBase_RemoveAt_char {
template <class TKEY, class TVAL>
struct NiTMapItem
{
	NiTMapItem* m_pkNext;  // 00
	TKEY        m_key;     // 08
	TVAL        m_val;     // 10
};

// src: Gamebryo NiTMapBase::RemoveAt (hash map with virtual key policy)
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
	typedef NiTMapItem<TKEY, TVAL> Item;

	virtual ~NiTMapBase();
	virtual uint32_t KeyToHashIndex(TKEY a_key);                 // 08
	virtual bool IsKeysEqual(TKEY a_key1, TKEY a_key2);          // 10
	virtual void SetValue(Item* a_item, TKEY a_key, TVAL a_val);  // 18
	virtual void ClearValue(Item* a_item);                       // 20
	virtual Item* NewItem();                                     // 28
	virtual void DeleteItem(Item* a_item);                       // 30

	bool NiTMapBase_RemoveAt_char(TKEY a_key);

	uint32_t m_uiHashSize;     // 08
	Item**   m_ppkHashTable;   // 10
	uint32_t m_uiCount;        // 18
};

template <>
bool NiTMapBase<uint64_t, uint64_t>::NiTMapBase_RemoveAt_char(uint64_t a_key)
{
	uint32_t index = KeyToHashIndex(a_key);
	Item* item = m_ppkHashTable[index];
	if (item) {
		if (IsKeysEqual(a_key, item->m_key)) {
			m_ppkHashTable[index] = item->m_pkNext;
			ClearValue(item);
			DeleteItem(item);
			m_uiCount--;
			return true;
		} else {
			Item* prev = item;
			Item* curr = prev->m_pkNext;
			while (curr) {
				if (IsKeysEqual(a_key, curr->m_key)) {
					prev->m_pkNext = curr->m_pkNext;
					ClearValue(curr);
					DeleteItem(curr);
					m_uiCount--;
					return true;
				}
				prev = curr;
				curr = curr->m_pkNext;
			}
		}
	}
	return false;
}
}   // namespace ns_NiTMapBase_RemoveAt_char

// @f4 0x141bbef40
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_SetAllocSize {
struct NiObjectGroup;  // NiObjectGroup

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>
struct NiObjectGroupPtrArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiObjectGroupPtrArraySmall32::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(NiObjectGroup*));
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_SetAllocSize

// @f4 0x141bbef80
namespace ns_NiTArray_SetAt_NiStream {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_SetAt_NiStream(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace ns_NiTArray_SetAt_NiStream

// @f4 0x141bbeff0
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt {
// Gamebryo NiTArray-style array with 32-bit sizes.
class IndexArray_141bbeff0
{
public:
    virtual ~IndexArray_141bbeff0();

    void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(uint32_t index, const uint32_t& element);

    uint32_t* base;     // 0x08
    uint32_t maxSize;   // 0x10
    uint32_t size;      // 0x14
    uint32_t usedSize;  // 0x18
    uint32_t growBy;    // 0x1c
};

void IndexArray_141bbeff0::NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(uint32_t index, const uint32_t& element)
{
        if (index >= size)
        {
            size = index + 1;
            if (element != 0)
                ++usedSize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++usedSize;
        }
        else if (base[index] != 0)
        {
            --usedSize;
        }
        base[index] = element;
    }
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt

// @f4 0x141bbf050
namespace ns_NiTLargeArray_SetAt {
// NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::SetAt
// src: PC_PDB_2019 0x141bbf050
// src: New Vegas twin NiTLargeArray::SetAt (fnv_decomp gamebryo2.2/corelibs/nimain/nistream.cpp), CC0

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& arPtr)
	{
		T* pNew = arPtr.m_pObject;
		T* pOld = m_pObject;
		if (pOld != pNew)
		{
			if (pNew)
				pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
	bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
	T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	virtual ~NiTLargeArray();
	void SetAt(unsigned int uiIndex, const T& element);

	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

template <class T, class TAlloc>
void NiTLargeArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
	if (uiIndex >= m_uiSize)
	{
		m_uiSize = uiIndex + 1;
		if (element != T(0))
			m_uiESize++;
	}
	else
	{
		if (element != T(0))
		{
			if (m_pBase[uiIndex] == T(0))
				m_uiESize++;
		}
		else
		{
			if (m_pBase[uiIndex] != T(0))
				m_uiESize--;
		}
	}
	m_pBase[uiIndex] = element;
}

template void NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >::SetAt(unsigned int, const NiPointer<NiObject>&);
}   // namespace ns_NiTLargeArray_SetAt

// @f4 0x141bbf0e0
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    bool operator!=(const BSFixedString& other) const { return data != other.data; }

    const char* data;
};

void BSFixedString_operator_assign(BSFixedString* target, const BSFixedString& value);

struct StringArray
{
    void* unk00;
    BSFixedString* data;
    uint32_t capacity;
    uint32_t size;
    uint32_t nonEmptyCount;

    void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(uint32_t index, const BSFixedString& value);
};

void StringArray::NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(uint32_t index, const BSFixedString& value)
{
    if (index >= size)
    {
        size = index + 1;
        if (value != BSFixedString(0))
            ++nonEmptyCount;
    }
    else
    {
        bool nonEmpty = value != BSFixedString(0);
        if (nonEmpty)
        {
            if (data[index] == BSFixedString(0))
                ++nonEmptyCount;
        }
        else
        {
            if (data[index] != BSFixedString(0))
                --nonEmptyCount;
        }
    }
    BSFixedString_operator_assign(&data[index], value);
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt

// @f4 0x141bbf1c0
namespace ns_NiTMapBase_SetAt_NiObject {
struct Node {
    Node* next;
    void* key;
    int value;
};

class Table {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(Node* node, void* key, int value);
    virtual void Unk_04();
    virtual Node* AllocateNode();

    uint64_t unk08;
    Node** buckets;
    uint32_t count;
};

void NiTMapBase_SetAt_NiTPointerAllocator(Table* table, void* key, int value)
{
    uint32_t index = table->Hash(key);
    for (Node* node = table->buckets[index]; node; node = node->next) {
        if (table->Equals(key, node->key)) {
            node->value = value;
            return;
        }
    }
    Node* created = table->AllocateNode();
    table->Initialize(created, key, value);
    created->next = table->buckets[index];
    table->buckets[index] = created;
    table->count++;
}
}   // namespace ns_NiTMapBase_SetAt_NiObject

// @f4 0x141bbf290
namespace ns_NiTStringTemplateMap_SetAt_ushort {
struct Node {
    Node* next;
    void* key;
    uint16_t value;
};

struct Pool {
    uint32_t count;
    uint32_t unk04;
};

class Table {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(Node* node, void* key, uint16_t value);
    virtual void Unk_04();
    virtual void Unk_05();

    uint64_t unk08;
    Node** buckets;
    Pool pool;
    uint8_t keepKey;
};

Node* BSPointerAllocator_Allocate(Pool* pool);

void NiTStringTemplateMap_SetAt_ushort(Table* table, void* key, uint16_t value)
{
    uint32_t index = table->Hash(key);
    for (Node* node = table->buckets[index]; node; node = node->next) {
        if (table->Equals(key, node->key)) {
            if (!table->keepKey)
                node->key = key;
            node->value = value;
            return;
        }
    }
    Node* created = BSPointerAllocator_Allocate(&table->pool);
    table->Initialize(created, key, value);
    created->next = table->buckets[index];
    table->buckets[index] = created;
    table->pool.count++;
}
}   // namespace ns_NiTStringTemplateMap_SetAt_ushort

// @f4 0x141bbf360
namespace ns_NiTStringTemplateMap_SetAt_NiObject {
struct LocalNode {
    LocalNode* next;
    void* key;
    void* value;
};

struct LocalPool {
    uint32_t count;
    uint32_t unk04;
};

class Table {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(LocalNode* node, void* key, void* value);
    virtual void Unk_04();
    virtual void Unk_05();

    uint64_t unk08;
    LocalNode** buckets;
    LocalPool pool;
    uint8_t keepKey;
};

struct Node;
struct Pool;
Node* BSPointerAllocator_Allocate(Pool* pool);

void NiTStringTemplateMap_SetAt_NiObject(Table* table, void* key, void* value)
{
    uint32_t index = table->Hash(key);
    for (LocalNode* node = table->buckets[index]; node; node = node->next) {
        if (table->Equals(key, node->key)) {
            if (!table->keepKey)
                node->key = key;
            node->value = value;
            return;
        }
    }
    LocalNode* created = reinterpret_cast<LocalNode*>(BSPointerAllocator_Allocate(reinterpret_cast<Pool*>(&table->pool)));
    table->Initialize(created, key, value);
    created->next = table->buckets[index];
    table->buckets[index] = created;
    table->pool.count++;
}
}   // namespace ns_NiTStringTemplateMap_SetAt_NiObject

// @f4 0x141bbf420
namespace ns_NiTArray_SetAtGrow_NiStream {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_NiStream(Object* object, uint32_t index);
void NiTArray_SetAt_NiStream(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_NiStream(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize_NiStream(object, object->offset + index);
    }
    NiTArray_SetAt_NiStream(object, index, context);
    return index;
}
}   // namespace ns_NiTArray_SetAtGrow_NiStream

// @f4 0x141bbf470
namespace ns_NiTLargeArray_SetAtGrow {
// A slot of the sparse array: one reference-counted pointer.
struct Slot
{
    void* m_pObject;  // 0x00
};

// The sparse slot array; only the fields this wrapper touches are modelled.
struct SlotArray
{
    unsigned char m_pad000[0x08];  // 0x00
    Slot* m_data;                  // 0x08
    unsigned int m_size;           // 0x10
    unsigned int m_field14;        // 0x14
    unsigned int m_field18;        // 0x18
    unsigned int m_growBy;         // 0x1c
};

extern "C" void NiTLargeArray_SetSize(SlotArray* self, unsigned int count);
extern "C" void NiTLargeArray_SetAt(SlotArray* self, unsigned int index, const Slot* value);

// Stores the pointer at the index, growing the array far enough to hold it.
unsigned int NiTLargeArray_SetAtGrow(SlotArray* self, unsigned int index, const Slot* value)
{
    if (index >= self->m_size)
        NiTLargeArray_SetSize(self, self->m_growBy + index);
    NiTLargeArray_SetAt(self, index, value);
    return index;
}
}   // namespace ns_NiTLargeArray_SetAtGrow

// @f4 0x141bbf4c0
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAtGrow {
struct ArrayElement;

struct GrowableArray
{
    const void* dispatch;
    ArrayElement* entries;
    uint32_t capacity;
    uint32_t size;
    uint32_t occupiedCount;
    uint32_t growthStep;
};

void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(GrowableArray* array, uint32_t capacity);
void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(GrowableArray* array, uint32_t index, const ArrayElement& value);

uint32_t NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAtGrow(GrowableArray* array, uint32_t index, const ArrayElement& value)
{
    if (index >= array->capacity)
        NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(array, index + array->growthStep);
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(array, index, value);
    return index;
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAtGrow

// @f4 0x141bbf510
namespace ns_NiTArray_SetSize_NiStream {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_SetSize_NiStream(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_SetSize_NiStream

// @f4 0x141bbf600
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc
void NiFree(void* p);

// Gamebryo NiTPrimitiveArray<uint32_t> (src: Gamebryo SDK layout) with 32-bit sizes.
class IntArray
{
public:
    virtual ~IntArray();
    void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(uint32_t newMaxSize);

    uint32_t* base;         // 0x08
    uint32_t maxSize;       // 0x10
    uint32_t size;          // 0x14
    uint32_t usedSize;      // 0x18
};

void IntArray::NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(uint32_t newMaxSize)
{
    if (newMaxSize == maxSize)
        return;

    if (newMaxSize < size)
    {
        for (uint32_t i = newMaxSize; i < size; ++i)
        {
            if (base[i] != 0)
            {
                base[i] = 0;
                --usedSize;
            }
        }
        size = newMaxSize;
    }

    uint32_t* saved = base;
    maxSize = newMaxSize;
    if (newMaxSize > 0)
    {
        base = (uint32_t*)NiMalloc_uint64(newMaxSize * sizeof(uint32_t));
        for (uint32_t i = 0; i < size; ++i)
            base[i] = saved[i];
        for (uint32_t i = size; i < maxSize; ++i)
            base[i] = 0;
    }
    else
    {
        base = 0;
    }
    NiFree(saved);
}
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize

// @f4 0x141bbf880
namespace ns_NiTMapBase_SetValue_ushort {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned short u10;
};

void NiTMapBase_SetValue_ushort(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned short auiArg3)
{
	apArg1->u8 = auiArg2;
	apArg1->u10 = (unsigned short)auiArg3;
}
}   // namespace ns_NiTMapBase_SetValue_ushort

// @f4 0x141bbf890
namespace ns_NiTMapBase_SetValue_char_NiObject {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue_NiObject(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::NiTMapBase_SetValue_NiObject(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace ns_NiTMapBase_SetValue_char_NiObject

// @f4 0x141bbf8a0
namespace ns_NiTMapBase_SetValue_NiObject_uint {
struct Record
{
    unsigned __int64 field00;
    void* object;
    unsigned int value;
};

// src: reasoned - assigns the record's pointer and 32-bit value.
void SetRecordPointerAndValue(const void*, Record* record, void* object, unsigned int value)
{
    record->object = object;
    record->value = value;
}
}   // namespace ns_NiTMapBase_SetValue_NiObject_uint

// @f4 0x141bbf8b0
namespace ns_NiTStringTemplateMap_SetValue_ushort {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc

struct Node {
    void* next;                 // 0x00
    const char* key;            // 0x08
    uint16_t value;             // 0x10
};

class StringMap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void NiTStringTemplateMap_SetValue(Node* node, const char* key, uint16_t value);

    uint8_t pad08[0x18];
    bool copyKeys;              // 0x20
};

void StringMap::NiTStringTemplateMap_SetValue(Node* node, const char* key, uint16_t value)
{
    if (copyKeys) {
        size_t size = strlen(key) + 1;
        char* copy = (char*)NiMalloc_uint64(size);
        node->key = copy;
        strcpy_s(copy, size, key);
    } else {
        node->key = key;
    }
    node->value = value;
}
}   // namespace ns_NiTStringTemplateMap_SetValue_ushort

// @f4 0x141bbf940
namespace ns_NiTStringTemplateMap_SetValue_NiObject {
// src: RTTI (NiTStringTemplateMap<NiTPointerMap<const char*, NiObject*(*)()>, NiObject*(*)()>, slot 3);
// Gamebryo NiTStringTemplateMap::SetValue: copy the key when the map owns its strings.

void* NiMalloc_uint64(size_t size);  // NiAlloc-style allocator

typedef void* (*CreateFunction)();

struct NiTMapItem
{
    NiTMapItem* m_pkNext;      // 00
    const char* m_key;         // 08
    CreateFunction m_val;      // 10
};

class NiTStringTemplateMap
{
public:
    virtual ~NiTStringTemplateMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val);

    unsigned int m_uiHashSize;         // 08
    NiTMapItem** m_ppkHashTable;       // 10
    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
        unsigned int m_uiReserved;     // layout only: the allocator spans 8 bytes in this build
    } m_kAllocator;                    // 18
    bool m_bCopy;                      // 20
};

// src: reasoned name (Gamebryo NiTStringTemplateMap::SetValue)
void NiTStringTemplateMap::SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val)
{
    if (m_bCopy)
    {
        size_t stLen = strlen(pcKey) + 1;
        pkItem->m_key = (const char*)NiMalloc_uint64(stLen);
        strcpy_s((char*)pkItem->m_key, stLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace ns_NiTStringTemplateMap_SetValue_NiObject

// @f4 0x142aef420
namespace ns_init_NiStream_ms_kCleanupCriticalSection {
extern unsigned char NiStream_ms_kCleanupCriticalSection[];
extern unsigned char atexit_NiStream_ms_kCleanupCriticalSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NiStream_ms_kCleanupCriticalSection()
{
    InitializeCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    atexit_atonexit((void (*)())&atexit_NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_init_NiStream_ms_kCleanupCriticalSection

// @f4 0x142aef470
namespace ns_init_ISQRT_FACTOR_NiStream {
// init_ISQRT_FACTOR_NiStream: static initialiser: ISQRT_FACTOR_NiStream = real_bf000000 / (a * sqrt(a)) * real_3f800a31,
// where a = real_3f758559.

extern float real_3f758559;
extern float real_3f800a31;
extern float real_bf000000;
extern float ISQRT_FACTOR_NiStream;

void init_ISQRT_FACTOR_NiStream()
{
    __m128 value = _mm_load_ss(&real_3f758559);
    __m128 numerator = _mm_load_ss(&real_bf000000);
    __m128 scale = _mm_mul_ss(_mm_sqrt_ps(value), value);
    ISQRT_FACTOR_NiStream = _mm_cvtss_f32(_mm_div_ss(numerator, scale)) * real_3f800a31;
}
}   // namespace ns_init_ISQRT_FACTOR_NiStream

// @f4 0x142bfe090
namespace ns_atexit_NiStream_ms_kCleanupCriticalSection {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NiStream_ms_kCleanupCriticalSection;

void atexit_NiStream_ms_kCleanupCriticalSection()
{
    DeleteCriticalSection(&NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_atexit_NiStream_ms_kCleanupCriticalSection

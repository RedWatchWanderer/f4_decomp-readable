// Functions of Scaleform/kernel/SF_String in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142124140
namespace ns_Scaleform_String_AppendString_char_int64 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = Scaleform_Memory_pGlobalHeap;
                break;
            case HT_Local:
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        void AppendString(const char* putf8str, __int64 utf8StrSz = -1);

    protected:
        DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt size1, const char* pdata2, UPInt size2);

    public:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    // src: PC_PDB_2019 0x142124140
    void String::AppendString(const char* putf8str, __int64 utf8StrSz)
    {
        if (!putf8str || !utf8StrSz)
            return;
        if (utf8StrSz == -1)
            utf8StrSz = (__int64)strlen(putf8str);

        DataDesc* pdata = GetData();
        UPInt oldSize = pdata->GetSize();

        SetData(AllocDataCopy2(GetHeap(), oldSize + (UPInt)utf8StrSz, 0, pdata->Data, oldSize, putf8str, (UPInt)utf8StrSz));
        pdata->Release();
    }
}
}   // namespace ns_Scaleform_String_AppendString_char_int64

// @f4 0x142124240
namespace ns_Scaleform_String_AppendString_wchar_t_int64 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = Scaleform_Memory_pGlobalHeap;
                break;
            case HT_Local:
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        void AppendString(const wchar_t* pstr, __int64 len = -1);

    protected:
        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

    public:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    // src: PC_PDB_2019 0x142124240
    void String::AppendString(const wchar_t* pstr, __int64 len)
    {
        if (!pstr)
            return;

        DataDesc* pdata = GetData();
        UPInt oldSize = pdata->GetSize();
        UPInt encodeSize = (UPInt)UTF8Util::GetEncodeStringSize(pstr, len);

        DataDesc* pnewData = AllocDataCopy1(GetHeap(), oldSize + encodeSize, 0, pdata->Data, oldSize);
        UTF8Util::EncodeString(pnewData->Data + oldSize, pstr, len);
        SetData(pnewData);
        pdata->Release();
    }
}
}   // namespace ns_Scaleform_String_AppendString_wchar_t_int64

// @f4 0x142124340
namespace ns_Scaleform_StringBuffer_AppendString_char_int64 {
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_AppendString_char_int64(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  int64_t value1;

  if ((argument2 != 0) && (argument3 != 0)) {
    if (argument3 == -1) {
      argument3 = -1;
      do {
        argument3 = argument3 + 1;
      } while (*(char *)(argument2 + argument3) != '\0');
    }
    value1 = argument1[1];
    Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value1 + argument3));
    memcpy((void *)(*argument1 + value1), (const void *)(argument2), (size_t)(argument3));
  }
  return;
}
}   // namespace ns_Scaleform_StringBuffer_AppendString_char_int64

// @f4 0x1421243b0
namespace ns_Scaleform_StringBuffer_AppendString_wchar_t_int64 {
extern void Scaleform_UTF8Util_EncodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetEncodeStringSize(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_AppendString_wchar_t_int64(int64_t *argument1,int64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int64_t value2;

  if (argument2 != 0) {
    value2 = Scaleform_UTF8Util_GetEncodeStringSize((uint64_t)(argument2), (uint64_t)(argument3));
    value1 = argument1[1];
    Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value1 + value2));
    Scaleform_UTF8Util_EncodeString((uint64_t)(*argument1 + value1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  return;
}
}   // namespace ns_Scaleform_StringBuffer_AppendString_wchar_t_int64

// @f4 0x142124420
namespace ns_Scaleform_String_AssignString_Scaleform_String_InitStruct_u_int64 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = Scaleform_Memory_pGlobalHeap;
                break;
            case HT_Local:
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char* pbuffer, UPInt size) const = 0;
        };

        void AssignString(const InitStruct& src, UPInt size);
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    // src: PC_PDB_2019 0x142124420
    void String::AssignString(const InitStruct& src, UPInt size)
    {
        DataDesc* poldData = GetData();
        DataDesc* pnewData = AllocData(GetHeap(), size, 0);
        src.InitString(pnewData->Data, size);
        SetData(pnewData);
        poldData->Release();
    }
}
}   // namespace ns_Scaleform_String_AssignString_Scaleform_String_InitStruct_u_int64

// @f4 0x142124510
namespace ns_Scaleform_String_AssignString_char_u_int64 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = Scaleform_Memory_pGlobalHeap;
                break;
            case HT_Local:
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        void AssignString(const char* putf8str, UPInt size);
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    // src: PC_PDB_2019 0x142124510
    void String::AssignString(const char* putf8str, UPInt size)
    {
        DataDesc* poldData = GetData();
        DataDesc* pnewData = AllocData(GetHeap(), size, 0);
        memcpy(pnewData->Data, putf8str, size);
        SetData(pnewData);
        poldData->Release();
    }
}
}   // namespace ns_Scaleform_String_AssignString_char_u_int64

// @f4 0x142124600
namespace ns_Scaleform_String_BernsteinHashFunction {
struct String
{
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed);
};

// src: PC_PDB_2019 0x142124600
unsigned __int64 String::BernsteinHashFunction(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed)
{
    const unsigned char* data = (const unsigned char*)pdataIn;
    while (size-- > 0)
        seed = ((seed << 5) + seed) ^ data[size];
    return seed;
}
}   // namespace ns_Scaleform_String_BernsteinHashFunction

// @f4 0x142124630
namespace ns_Scaleform_String_BernsteinHashFunctionCIS {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

inline int SFtolower(int c) {
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}

class String {
public:
    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed);

    void* pData;
};

// src: PC_PDB_2019 0x142124630
UPInt String::BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed) {
    const UByte* pdata = static_cast<const UByte*>(pdataIn);
    UPInt h = seed;
    while (size > 0) {
        size--;
        h = ((h << 5) + h) ^ static_cast<UPInt>(SFtolower(pdata[size]));
    }
    return h;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_String_BernsteinHashFunctionCIS

// @f4 0x142124670
namespace ns_Scaleform_String_Clear {
namespace Scaleform {

// The global allocator interface; Free is its thirteenth virtual function.
class MemoryHeap {
public:
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Free(void* block) = 0;
};

// Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
public:
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    struct DataDesc {
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0) {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }

        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)HT_Mask); }
    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    void SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }

    void Clear();

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// String::NullData
extern String::DataDesc Scaleform_String_NullData;

// src: PC_PDB_2019 0x142124670
void String::Clear()
{
    Scaleform_String_NullData.AddRef();
    GetData()->Release();
    SetData(&Scaleform_String_NullData);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_String_Clear

// @f4 0x1421246c0
namespace ns_Scaleform_StringBuffer_Clear {
namespace Scaleform {

class MemoryHeap;

class StringBuffer {
public:
    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;

    void Resize(unsigned __int64 newSize);
};

} // namespace Scaleform

// Clears the buffer by resizing it to zero length; the call is tail-jumped.
void Scaleform_StringBuffer_Clear(Scaleform::StringBuffer* pThis)
{
    pThis->Resize(0);
}
}   // namespace ns_Scaleform_StringBuffer_Clear

// @f4 0x1421246d0
namespace ns_Scaleform_String_CompareNoCase_char_char {
void Scaleform_SFstricmp();

void Scaleform_String_CompareNoCase_char_char(void)
{
    Scaleform_SFstricmp();
    return;
}
}   // namespace ns_Scaleform_String_CompareNoCase_char_char

// @f4 0x1421246e0
namespace ns_Scaleform_String_CompareNoCase_char_char_int64 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;

    inline int SFtolower(int c)
    {
        return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
    }

    class String
    {
    public:
        struct DataDesc;

        static int CompareNoCase(const char* a, const char* b, SPInt len);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Case-insensitive comparison of at most len bytes; a shorter b compares by length.
// src: PC_PDB_2019 0x1421246e0
int Scaleform::String::CompareNoCase(const char* a, const char* b, SPInt len)
{
    if (len)
    {
        SPInt f, l;
        SPInt slen = len;
        const char* s = b;
        do
        {
            f = (SPInt)SFtolower((int)(*(a++)));
            l = (SPInt)SFtolower((int)(*(b++)));
        } while (--len && f && (f == l) && *b != 0);

        if (f == l && (len != 0 || *b != 0))
        {
            f = (SPInt)slen;
            l = (SPInt)strlen(s);
            return int(f - l);
        }
        return int(f - l);
    }
    else
        return (0 - (int)strlen(b));
}
}   // namespace ns_Scaleform_String_CompareNoCase_char_char_int64

// @f4 0x1421247a0
namespace ns_Scaleform_StringDH_CopyConstructHelper {
// src: PC_PDB_2019 0x1421247a0

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class String {
public:
    enum FlagConstants {
        Flag_LengthIsSizeShift = (sizeof(size_t) * 8 - 1)
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() {
            _InterlockedExchangeAdd(&RefCount, 1);
        }

        size_t GetSize() const {
            return Size & ~(size_t(1) << Flag_LengthIsSizeShift);
        }

        bool LengthIsSize() const {
            return (Size & (size_t(1) << Flag_LengthIsSizeShift)) != 0;
        }
    };

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    HeapType GetHeapType() const {
        return static_cast<HeapType>(HeapTypeBits & HT_Mask);
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(HT_Mask));
    }

    void SetData(DataDesc* pdata) {
        pData = pdata;
    }

    MemoryHeap* GetHeap() const;

protected:
    DataDesc* AllocDataCopy1(MemoryHeap* pheap, size_t size, size_t sizeFlag, const char* pdata, size_t copySize);
};

class StringDH : public String {
    MemoryHeap* pHeap;

    void CopyConstructHelper(const String& src, MemoryHeap* pheap);

public:
    MemoryHeap* GetHeap() const {
        return pHeap;
    }
};

inline MemoryHeap* String::GetHeap() const {
    MemoryHeap* pheap = 0;
    switch (GetHeapType()) {
    case HT_Global:
        pheap = Scaleform_Memory_pGlobalHeap;
        break;
    case HT_Local:
        pheap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
        break;
    case HT_Dynamic:
        pheap = static_cast<const StringDH*>(this)->GetHeap();
        break;
    default:
        break;
    }
    return pheap;
}

void StringDH::CopyConstructHelper(const String& src, MemoryHeap* pheap) {
    DataDesc* pdata = src.GetData();
    MemoryHeap* psrcHeap = src.GetHeap();

    if (!pheap) {
        pheap = psrcHeap;
    }
    pHeap = pheap;

    if (psrcHeap == pheap) {
        pdata->AddRef();
        SetData(pdata);
        HeapTypeBits |= HT_Dynamic;
    } else {
        size_t size = pdata->GetSize();
        size_t sizeFlag = pdata->Size & (size_t(1) << Flag_LengthIsSizeShift);
        SetData(AllocDataCopy1(pheap, size, sizeFlag, pdata->Data, size));
        HeapTypeBits |= HT_Dynamic;
    }
}

}
}   // namespace ns_Scaleform_StringDH_CopyConstructHelper

// @f4 0x142124880
namespace ns_Scaleform_StringLH_CopyConstructHelper {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class String
{
protected:
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7fffffffffffffffULL; }
        uint64_t GetLengthFlag() const { return Size & 0x8000000000000000ULL; }
    };

    DataDesc* AllocDataCopy1(MemoryHeap* pheap, uint64_t size, uint64_t heapType, const char* psrc, uint64_t copySize);

public:
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    void* pHeap;
};

class StringLH : public String
{
public:
    void CopyConstructHelper(const String& src);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142124880
void Scaleform::StringLH::CopyConstructHelper(const String& src)
{
    DataDesc* pdata = (DataDesc*)(src.HeapTypeBits & ~(uint64_t)3);
    MemoryHeap* pheap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
    MemoryHeap* srcHeap = 0;
    switch ((uint32_t)src.HeapTypeBits & 3)
    {
    case 0:
        srcHeap = Scaleform_Memory_pGlobalHeap;
        break;
    case 1:
        srcHeap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(&src);
        break;
    case 2:
        srcHeap = (MemoryHeap*)src.pHeap;
        break;
    }
    if (srcHeap == pheap)
    {
        _InterlockedExchangeAdd((long*)&pdata->RefCount, 1);
        pData = (DataDesc*)((uint64_t)pdata | 1);
    }
    else
    {
        pData = (DataDesc*)((uint64_t)AllocDataCopy1(pheap, pdata->GetSize(), pdata->GetLengthFlag(), pdata->Data, pdata->GetSize()) | 1);
    }
}
}   // namespace ns_Scaleform_StringLH_CopyConstructHelper

// @f4 0x142124d40
namespace ns_Scaleform_StringDataPtr_FindLastChar {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class StringDataPtr {
public:
    SPInt FindLastChar(char c, UPInt init_ind) const;

    const char* pStr;
    UPInt Size;
};

// src: PC_PDB_2019 0x142124d40
SPInt StringDataPtr::FindLastChar(char c, UPInt init_ind) const {
    if (init_ind == ~UPInt(0) || init_ind > Size) {
        init_ind = Size;
    } else {
        ++init_ind;
    }
    for (UPInt i = init_ind; i > 0; --i) {
        if (pStr[i - 1] == c) {
            return SPInt(i - 1);
        }
    }
    return -1;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringDataPtr_FindLastChar

// @f4 0x142124d80
namespace ns_Scaleform_StringDataPtr_FindSubstring {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;

    class StringDataPtr
    {
    public:
        UPInt GetSize() const { return Size; }
        bool IsEmpty() const { return GetSize() == 0; }
        const char& operator[](UPInt index) const { return pStr[index]; }

        SPInt FindSubstring(const StringDataPtr& s, UPInt init_ind) const;

        const char* pStr;
        UPInt Size;
    };
}

// Searches for s from init_ind on; restarts the match at the next byte after a mismatch.
// src: PC_PDB_2019 0x142124d80
Scaleform::SPInt Scaleform::StringDataPtr::FindSubstring(const StringDataPtr& s, UPInt init_ind) const
{
    if (s.IsEmpty())
        return -1;

    UPInt j = 0;
    char c = s[0];
    const UPInt last = s.GetSize() - 1;
    for (UPInt i = init_ind; i < GetSize(); ++i)
    {
        if (pStr[i] == c)
        {
            if (j == last)
                return i - s.GetSize();
            c = s[++j];
        }
        else if (j != 0)
        {
            j = 0;
            c = s[0];
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_StringDataPtr_FindSubstring

// @f4 0x142124e00
namespace ns_Scaleform_String_GetCharAt {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
        UInt32 GetCharAt(SPInt index, const char* putf8str, SPInt length);
    }

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & 0x7fffffffffffffffULL; }
            bool LengthIsSize() const { return (Size & 0x8000000000000000ULL) != 0; }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        UInt32 GetCharAt(UPInt index) const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Returns the character at the given character index (a byte index when the string is known to be all one-byte).
// src: PC_PDB_2019 0x142124e00
Scaleform::UInt32 Scaleform::String::GetCharAt(UPInt index) const
{
    SPInt i = (SPInt)index;
    DataDesc* data = GetData();
    const char* buf = data->Data;
    if (data->LengthIsSize())
    {
        buf += i;
        return UTF8Util::DecodeNextChar_Advance0(&buf);
    }
    return UTF8Util::GetCharAt(i, buf, data->GetSize());
}
}   // namespace ns_Scaleform_String_GetCharAt

// @f4 0x142124e60
namespace ns_Scaleform_String_GetFirstCharAt {
namespace Scaleform {

namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & ~(1ull << 63); }
    };

    unsigned long GetFirstCharAt(unsigned __int64 index, const char** offset) const;

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~3ull); }
};

// src: PC_PDB_2019 0x142124e60
unsigned long String::GetFirstCharAt(unsigned __int64 index, const char** offset) const
{
    DataDesc* pdata = GetData();
    const char* buf = pdata->Data;
    const char* end = buf + pdata->GetSize();
    unsigned long c;
    do
    {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
        index--;
        if (buf >= end)
            return c;
    } while ((__int64)index >= 0);
    *offset = buf;
    return c;
}

}
}   // namespace ns_Scaleform_String_GetFirstCharAt

// @f4 0x142124f30
namespace ns_Scaleform_String_GetLength {
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);

uint64_t Scaleform_String_GetLength(uint64_t *argument1)
{
  uint64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value2 = (uint64_t *)(*argument1 & 0xfffffffffffffffc);
  value3 = *value2 & 0x7fffffffffffffff;
  if ((*value2 & 0x8000000000000000) != 0) {
    return value3;
  }
  value1 = Scaleform_UTF8Util_GetLength((uint64_t)((int64_t)value2 + 0xc), (uint64_t)(value3));
  if (value1 == value3) {
    *value2 = *value2 | 0x8000000000000000;
  }
  return value1;
}
}   // namespace ns_Scaleform_String_GetLength

// @f4 0x142124fa0
namespace ns_Scaleform_StringBuffer_GetLength {
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);

int64_t Scaleform_StringBuffer_GetLength(uint64_t *argument1)
{
  int64_t value1;

  if (*(char *)(argument1 + 4) != '\0') {
    return argument1[1];
  }
  value1 = Scaleform_UTF8Util_GetLength((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  if (value1 == argument1[1]) {
    *(uint8_t *)(argument1 + 4) = 1;
  }
  return value1;
}
}   // namespace ns_Scaleform_StringBuffer_GetLength

// @f4 0x142125000
namespace ns_Scaleform_String_GetNextChar {
extern uint64_t Scaleform_UTF8Util_DecodeNextChar_Advance0(uint64_t);

void Scaleform_String_GetNextChar(uint64_t argument1,int64_t *argument2)
{
  int value1;

  value1 = (int)Scaleform_UTF8Util_DecodeNextChar_Advance0((uint64_t)(argument2));
  if (value1 == 0) {
    *argument2 = *argument2 + -1;
  }
  return;
}
}   // namespace ns_Scaleform_String_GetNextChar

// @f4 0x142125020
namespace ns_Scaleform_StringDataPtr_GetNextToken {
struct ByteRange {
    const uint8_t* data;
    uint64_t length;
};

ByteRange* Scaleform_StringDataPtr_GetNextToken(const ByteRange* input, ByteRange* result, uint8_t searchChar)
{
    uint64_t index = 0;
    const uint8_t* data = input->data;
    uint64_t length = input->length;

    if (length != 0) {
        do {
            uint8_t ch = *(const uint8_t*)((uintptr_t)index + (uintptr_t)data);
            if (ch == 0)
                break;
            if (ch == searchChar)
                break;
            ++index;
        } while (index < length);
    }

    result->length = index;
    result->data = data;
    return result;
}
}   // namespace ns_Scaleform_StringDataPtr_GetNextToken

// @f4 0x142125060
namespace ns_Scaleform_StringDataPtr_GetTruncateWhitespace {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp, StringDataPtr::GetTruncateWhitespace
// src: PC_PDB_2019 0x142125060

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;

namespace UTF8Util {
    UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
}

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}

    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }

    static bool IsWhiteSpace(UInt32 c);
    StringDataPtr GetTruncateWhitespace() const;

private:
    const char* pStr;
    UPInt       Size;
};

bool StringDataPtr::IsWhiteSpace(UInt32 c)
{
    return (c == ' ' ||  c == '\n' || c == '\r' || c =='\t' || c == '\f' || c == '\v' ||
        (c >= 0x2000 && c <=0x200b) || c == 0x2028 || c == 0x2029 || c == 0x205f || c == 0x3000 );
}

StringDataPtr StringDataPtr::GetTruncateWhitespace() const
{
    const char* s = ToCStr();
    const char* b = s;
    const char* str = s;
    const char* e = s + GetSize();
    bool found_nws = false;

    while (b < e)
    {
        str = b;
        UInt32 c = UTF8Util::DecodeNextChar_Advance0(&b);

        if (!IsWhiteSpace(c))
        {
            found_nws = true;
            break;
        }
    }

    if (b == e && !found_nws)
        return StringDataPtr();

    const char* l = b;
    const char* enw = l;
    while (l < e)
    {
        UInt32 c = UTF8Util::DecodeNextChar_Advance0(&l);

        if (!IsWhiteSpace(c))
            enw = l;
    }

    if (str == ToCStr() && enw == e)
        return *this;

    return StringDataPtr(str, enw - str);
}

}
}   // namespace ns_Scaleform_StringDataPtr_GetTruncateWhitespace

// @f4 0x1421251a0
namespace ns_Scaleform_String_Insert {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            bool LengthIsSize() const { return GetLengthFlag() != 0; }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = Scaleform_Memory_pGlobalHeap;
                break;
            case HT_Local:
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        String& Insert(const char* substr, UPInt posAt, __int64 strSize = -1);

    protected:
        DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt size1, const char* pdata2, UPInt size2);

    public:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    namespace UTF8Util
    {
        __int64 GetByteIndex(__int64 index, const char* putf8str, __int64 length);
    }

    // src: PC_PDB_2019 0x1421251a0
    String& String::Insert(const char* substr, UPInt posAt, __int64 strSize)
    {
        DataDesc* poldData = GetData();
        UPInt oldSize = poldData->GetSize();
        UPInt insertSize = (strSize < 0) ? strlen(substr) : (UPInt)strSize;
        UPInt byteIndex = (poldData->LengthIsSize()) ? posAt : (UPInt)UTF8Util::GetByteIndex(posAt, poldData->Data, oldSize);

        DataDesc* pnewData = AllocDataCopy2(GetHeap(), oldSize + insertSize, 0, poldData->Data, byteIndex, substr, insertSize);
        memcpy(pnewData->Data + byteIndex + insertSize, poldData->Data + byteIndex, oldSize - byteIndex);
        SetData(pnewData);
        poldData->Release();
        return *this;
    }
}
}   // namespace ns_Scaleform_String_Insert

// @f4 0x142125540
namespace ns_Scaleform_String_Remove {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp, String::Remove
// src: PC_PDB_2019 0x142125540

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(UPInt size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
    virtual void  Slot13() {}
    virtual void  Slot14() {}
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace UTF8Util {
    SPInt GetLength(const char* putf8str, SPInt length = -1);
    SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length = -1);
}

class StringDH;

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        long  RefCount;
        char  Data[1];

        enum { Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1) };
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        UPInt GetLengthFlag() const { return Size & GetLengthFlagBit(); }
        bool LengthIsSize() const { return GetLengthFlag() != 0; }
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    inline HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
    inline void SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }


    DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                             const char* pdata1, UPInt copySize1,
                             const char* pdata2, UPInt copySize2);
    MemoryHeap* GetHeap() const;
    UPInt GetLength() const;
    void Remove(UPInt posAt, SPInt removeLength);
};

extern String::DataDesc Scaleform_String_NullData;

inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
{
    String::DataDesc* pdesc;
    if (size == 0)
    {
        pdesc = &Scaleform_String_NullData;
        pdesc->AddRef();
        return pdesc;
    }
    pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
    pdesc->Data[size] = 0;
    pdesc->RefCount = 1;
    pdesc->Size = size | lengthIsSize;
    return pdesc;
}

inline MemoryHeap* String::GetHeap() const
{
    MemoryHeap* pheap = 0;
    switch (GetHeapType())
    {
    case HT_Global:
        pheap = Scaleform_Memory_pGlobalHeap;
        break;
    case HT_Local:
        pheap = Scaleform_Memory_pGlobalHeap->GetHeapByAddress(this);
        break;
    case HT_Dynamic:
        pheap = *(MemoryHeap* const*)((const char*)this + 8);
        break;
    default:;
    }
    return pheap;
}

UPInt String::GetLength() const
{
    DataDesc* pdata = GetData();
    UPInt     length, size = pdata->GetSize();

    if (pdata->LengthIsSize())
        return size;

    length = (UPInt)UTF8Util::GetLength(pdata->Data, (UPInt)size);

    if (length == size)
        pdata->Size |= DataDesc::GetLengthFlagBit();

    return length;
}

void String::Remove(UPInt posAt, SPInt removeLength)
{
    DataDesc*   pdata = GetData();
    UPInt       oldSize = pdata->GetSize();
    UPInt       length = GetLength();

    if (posAt >= length)
        return;
    if ((posAt + removeLength) > length)
        removeLength = length - posAt;

    SPInt bytePos    = UTF8Util::GetByteIndex(posAt, pdata->Data, oldSize);
    SPInt removeSize = UTF8Util::GetByteIndex(removeLength, pdata->Data + bytePos, oldSize-bytePos);

    SetData(AllocDataCopy2(GetHeap(), oldSize - removeSize, pdata->GetLengthFlag(),
                           pdata->Data, bytePos,
                           pData->Data + bytePos + removeSize, (oldSize - bytePos - removeSize)));
    pdata->Release();
}

}
}   // namespace ns_Scaleform_String_Remove

// @f4 0x1421256b0
namespace ns_Scaleform_StringBuffer_Reserve {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Allocator
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void* unknown050(uint64_t size, uint64_t flags) = 0;
    virtual void* unknown058(void* oldPointer, uint64_t size) = 0;
};

struct StringBuffer
{
    void* data;
    uint8_t unknown008[0x8];
    uint64_t capacity;
    uint64_t length;
    uint8_t unknown020[0x8];
    Allocator* allocator;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_StringBuffer_Reserve(StringBuffer* object, uint64_t count)
{
    if (count < object->capacity)
        return;
    uint64_t oldLength = object->length;
    void* oldData = object->data;
    uint64_t newCapacity = (count + oldLength) & ~(oldLength - 1);
    object->capacity = newCapacity;
    if (oldData == NULL)
    {
        object->data = object->allocator->unknown050(newCapacity, 0);
        return;
    }
    object->data = Scaleform_Memory_pGlobalHeap->unknown058(oldData, newCapacity);
}
}   // namespace ns_Scaleform_StringBuffer_Reserve

// @f4 0x142125710
namespace ns_Scaleform_StringBuffer_Resize {
namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    class StringBuffer
    {
    public:
        void Reserve(UPInt _size)
        {
            if (_size >= BufferSize)
            {
                BufferSize = (_size + 1 + GrowSize - 1) & ~(GrowSize - 1);
                if (!pData)
                    pData = static_cast<char*>(pHeap->Alloc(BufferSize));
                else
                    pData = static_cast<char*>(Scaleform_Memory_pGlobalHeap->Realloc(pData, BufferSize));
            }
        }

        void Resize(UPInt _size);

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };
}

// Sets the byte size, growing the buffer in GrowSize steps, and keeps the text zero-terminated.
// src: PC_PDB_2019 0x142125710
void Scaleform::StringBuffer::Resize(UPInt _size)
{
    Reserve(_size);
    LengthIsSize = false;
    Size = _size;
    if (pData)
        pData[Size] = 0;
}
}   // namespace ns_Scaleform_StringBuffer_Resize

// @f4 0x1421257d0
namespace ns_Scaleform_StringBuffer_SetGrowSize {
struct CapacityHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t capacity;
};

uint8_t Scaleform_Alg_UpperBit(uint32_t value);

void Scaleform_StringBuffer_SetGrowSize(CapacityHolder* self, uint64_t requested)
{
    if (requested <= 0x10)
    {
        self->capacity = 0x10;
        return;
    }

    uint8_t shift = Scaleform_Alg_UpperBit((uint32_t)(requested - 1));
    int64_t rounded = (int64_t)(1 << shift);
    if (rounded == (int64_t)requested)
        rounded = (int64_t)requested;
    self->capacity = (uint64_t)rounded;
}
}   // namespace ns_Scaleform_StringBuffer_SetGrowSize

// @f4 0x142125830
namespace ns_Scaleform_String_Substring {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt GetSize() const { return Size & 0x7fffffffffffffffULL; }
            bool LengthIsSize() const { return (Size & 0x8000000000000000ULL) != 0; }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String()
        {
            pData = &Scaleform_String_NullData;
            Scaleform_String_NullData.AddRef();
        }

        UPInt GetLength() const;
        String Substring(UPInt start, UPInt end) const;

        // String::NullData
        static DataDesc Scaleform_String_NullData;


        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}

// Returns the characters [start, end) as a new string (empty when the range is empty or starts past the end).
// src: PC_PDB_2019 0x142125830
Scaleform::String Scaleform::String::Substring(UPInt start, UPInt end) const
{
    UPInt length = GetLength();
    if ((start >= length) || (start >= end))
        return String();

    DataDesc* pdata = GetData();
    if (pdata->LengthIsSize())
        return String(pdata->Data + start, end - start);

    SPInt byteStart = UTF8Util::GetByteIndex(start, pdata->Data, pdata->GetSize());
    SPInt byteCount = UTF8Util::GetByteIndex(end - start, pdata->Data + byteStart, pdata->GetSize() - byteStart);
    return String(pdata->Data + byteStart, byteCount);
}
}   // namespace ns_Scaleform_String_Substring

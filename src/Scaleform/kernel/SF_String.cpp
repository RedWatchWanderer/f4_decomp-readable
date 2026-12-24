// Functions of Scaleform/kernel/SF_String in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x142122a00
namespace ns_Scaleform_String_ctor_Scaleform_String_NoConstructor {
struct Obj
{
    void* Scaleform_String_ctor_Scaleform_String_NoConstructor();
};

void* Obj::Scaleform_String_ctor_Scaleform_String_NoConstructor()
{
    return this;
}
}   // namespace ns_Scaleform_String_ctor_Scaleform_String_NoConstructor

// @f4 0x142122a10
namespace ns_Scaleform_String_ctor_Scaleform_String_InitStruct_u_int64 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(uint64_t size, uint64_t flags);   // 0x50
};

struct StringData
{
    uint64_t Size;          // 0x00
    volatile int32_t RefCount;   // 0x08
    char Data[1];           // 0x0c
};

extern StringData Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct InitStruct
    {
        virtual void Slot0() const;
        virtual void InitString(char* buffer, uint64_t size) const = 0;
    };

    String(const InitStruct& src, uint64_t size);

    uintptr_t HeapTypeBits;     // 0x00
};

// src: PC_PDB_2019 0x142122a10
String::String(const InitStruct& src, uint64_t size)
{
    StringData* data;
    if (size == 0)
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        data = &Scaleform_String_NullData;
    }
    else
    {
        data = (StringData*)Scaleform_Memory_pGlobalHeap->Alloc(size + 0x10, 0);
        data->Data[size] = 0;
        data->RefCount = 1;
        data->Size = size;
    }
    HeapTypeBits = (uintptr_t)data;
    src.InitString(((StringData*)(HeapTypeBits & ~(uintptr_t)3))->Data, size);
}
}
}   // namespace ns_Scaleform_String_ctor_Scaleform_String_InitStruct_u_int64

// @f4 0x142122aa0
namespace ns_Scaleform_String_ctor_Scaleform_String {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual MemoryHeap* GetHeapByAddress(void const* p) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
protected:
    enum { Flag_LengthIsSizeShift = 63 };

    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffULL; }
        unsigned __int64 GetLengthFlag() const { return Size & 0x8000000000000000ULL; }
    };

    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    } DataDescUnion;

    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)HT_Mask);
        return u.pData;
    }

    DataDesc* AllocDataCopy1(MemoryHeap* pheap, unsigned __int64 size,
                             unsigned __int64 lengthIsSize, char const* pdata,
                             unsigned __int64 copySize);

public:
    String(String const& src);
};

class StringDH : public String
{
public:
    MemoryHeap* pHeap;
    MemoryHeap* GetHeap() const { return pHeap; }
};

// src: PC_PDB_2019 0x142122aa0
String::String(String const& src)
{
    DataDesc* pdata = src.GetData();

    MemoryHeap* pheap = 0;
    switch (src.GetHeapType())
    {
    case HT_Global:
        pheap = Scaleform_Memory_pGlobalHeap;
        break;
    case HT_Local:
        pheap = Scaleform_Memory_pGlobalHeap->GetHeapByAddress(&src);
        break;
    case HT_Dynamic:
        pheap = ((StringDH const*)&src)->GetHeap();
        break;
    default:
        break;
    }

    if (pheap == Scaleform_Memory_pGlobalHeap)
    {
        pData = pdata;
        pData->AddRef();
    }
    else
    {
        unsigned __int64 size = pdata->GetSize();
        pData = AllocDataCopy1(Scaleform_Memory_pGlobalHeap, size, pdata->GetLengthFlag(),
                               pdata->Data, size);
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_String_ctor_Scaleform_String

// @f4 0x142122b50
namespace ns_Scaleform_String_ctor_Scaleform_StringBuffer {
struct Object;

struct StringData {
    size_t length;
    uint32_t refCount;
    char chars[1];
};

struct Source {
    const char* name;
    size_t length;
};

struct Allocator {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(size_t size, uint32_t flags) = 0;
};

extern char string_2;
extern void* Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;
extern Object* Scaleform_Memory_pGlobalHeap;

StringData** Scaleform_String_ctor_Scaleform_StringBuffer(StringData** out, const Source* source)
{
    const char* name = source->name;
    size_t length = source->length;
    const char* text = name != 0 ? name : &string_2;

    StringData* data;
    if (length == 0)
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        data = reinterpret_cast<StringData*>(&Scaleform_String_NullData);
    }
    else
    {
        data = (StringData*)(*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk50(length + 0x10, 0);
        data->chars[length] = 0;
        data->refCount = 1;
        data->length = length;
    }

    memcpy(data->chars, text, length);
    *out = data;
    return out;
}
}   // namespace ns_Scaleform_String_ctor_Scaleform_StringBuffer

// @f4 0x142122bf0
namespace ns_Scaleform_String_ctor_char_char_char {
namespace Scaleform
{
class MemoryHeap;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };

    String(const char* pdata1, const char* pdata2, const char* pdata3);

    DataDesc* pData;

protected:
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, uint64_t size, uint64_t flags, const char* str1, uint64_t len1, const char* str2, uint64_t len2);
};

// src: PC_PDB_2019 0x142122bf0
String::String(const char* pdata1, const char* pdata2, const char* pdata3)
{
    uint64_t len1 = pdata1 ? strlen(pdata1) : 0;
    uint64_t len2 = pdata2 ? strlen(pdata2) : 0;
    uint64_t len3 = pdata3 ? strlen(pdata3) : 0;
    DataDesc* data = AllocDataCopy2(Scaleform_Memory_pGlobalHeap, len1 + len2 + len3, 0, pdata1, len1, pdata2, len2);
    memcpy(data->Data + len1 + len2, pdata3, len3);
    pData = data;
}
}
}   // namespace ns_Scaleform_String_ctor_char_char_char

// @f4 0x142122cc0
namespace ns_Scaleform_String_ctor_char {
struct Object;

struct Allocator
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(size_t size, uint32_t flags) = 0;
};

struct String
{
    size_t length;
    uint32_t refCount;
    char data[1];
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern long Scaleform_String_NullData_RefCount;
extern void* Scaleform_String_NullData;

String** Scaleform_String_ctor_char(String** out, const char* str)
{
    size_t length;
    if (str != 0)
        length = strlen(str);
    else
        length = 0;

    String* result;
    if (length != 0)
    {
        result = static_cast<String*>((*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk50(length + 0x10, 0));
        result->data[length] = 0;
        result->refCount = 1;
        result->length = length;
    }
    else
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        result = reinterpret_cast<String*>(&Scaleform_String_NullData);
    }

    memcpy(result->data, str, length);
    *out = result;
    return out;
}
}   // namespace ns_Scaleform_String_ctor_char

// @f4 0x142122d60
namespace ns_Scaleform_String_ctor_char_u_int64 {
struct Object;

struct Allocator
{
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
    virtual void* unk50(uint64_t size, uint32_t flags);
};

struct StringObject
{
    uint64_t length;
    uint32_t refCount;
    char data[1];
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

StringObject** Scaleform_String_ctor_char_u_int64(StringObject** out, const void* source, uint64_t length)
{
    StringObject* result;
    if (length == 0)
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        result = reinterpret_cast<StringObject*>(&Scaleform_String_NullData);
    }
    else
    {
        result = (StringObject*)(*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk50(length + 0x10, 0);
        result->data[length] = 0;
        result->refCount = 1;
        result->length = length;
    }
    memcpy(result->data, source, length);
    *out = result;
    return out;
}
}   // namespace ns_Scaleform_String_ctor_char_u_int64

// @f4 0x142122df0
namespace ns_Scaleform_String_ctor_wchar_t {
extern void *Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

void Scaleform_String_operator_assign_wchar_t();

struct UnkObject {
    void *vftable;
};

UnkObject *Scaleform_String_ctor_wchar_t(UnkObject *object, void *tag)
{
    object->vftable = &Scaleform_String_NullData;
    _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
    if (tag != 0)
        Scaleform_String_operator_assign_wchar_t();
    return object;
}
}   // namespace ns_Scaleform_String_ctor_wchar_t

// @f4 0x142122e30
namespace ns_Scaleform_String_ctor_Scaleform_StringDataPtr {
struct Object;

struct StringView
{
    const char* text;
    size_t length;
};

struct StringObject
{
    size_t length;
    uint32_t refCount;
    char data[1];
};

struct Allocator
{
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
    virtual void* unk50(size_t size, uint32_t flags);
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

StringObject** Scaleform_String_ctor_Scaleform_StringDataPtr(StringObject** out, const StringView* view)
{
    size_t length = view->length;
    const char* text = view->text;
    StringObject* object;

    if (length == 0) {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        object = reinterpret_cast<StringObject*>(&Scaleform_String_NullData);
    } else {
        Allocator* allocator = (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap));
        object = (StringObject*)allocator->unk50(length + 0x10, 0);
        object->data[length] = 0;
        object->refCount = 1;
        object->length = length;
    }

    memcpy(&object->data, text, length);
    *out = object;
    return out;
}
}   // namespace ns_Scaleform_String_ctor_Scaleform_StringDataPtr

// @f4 0x142122ec0
namespace ns_Scaleform_String_ctor_void {
namespace Scaleform {
class String {
public:
    struct DataDesc { size_t Size; volatile long RefCount; };
    String();
    uintptr_t HeapTypeBits;
};
}
extern Scaleform::String::DataDesc Scaleform_String_NullData;   // String::NullData
extern volatile long Scaleform_String_NullData_RefCount;                 // String::NullData.RefCount

// src: PC_PDB_2019 0x142122ec0
Scaleform::String::String() {
    HeapTypeBits = reinterpret_cast<uintptr_t>(&Scaleform_String_NullData);
    _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
}
}   // namespace ns_Scaleform_String_ctor_void

// @f4 0x142122ee0
namespace ns_Scaleform_StringBuffer_ctor_Scaleform_StringBuffer_Scaleform_MemoryHeap {
extern char string_2;

struct SourceDesc {
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t flag;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t flag;
    uint64_t unk28;
};

void Scaleform_StringBuffer_AppendString_char_int64(Target* target, const char* name, uint64_t arg);

Target* Scaleform_StringBuffer_ctor_Scaleform_StringBuffer_Scaleform_MemoryHeap(Target* target, SourceDesc* source, uint64_t arg)
{
    Target* self = target;
    self->unk18 = 0x200;
    self->unk28 = arg;
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->flag = 0;

    const char* name = source->name;
    uint64_t extra = source->unk08;
    const char* chosen = name != 0 ? name : &string_2;
    Scaleform_StringBuffer_AppendString_char_int64(self, chosen, extra);

    self->flag = source->flag;
    return self;
}
}   // namespace ns_Scaleform_StringBuffer_ctor_Scaleform_StringBuffer_Scaleform_MemoryHeap

// @f4 0x142122f40
namespace ns_Scaleform_StringBuffer_ctor_Scaleform_String_Scaleform_MemoryHeap {
extern void Scaleform_StringBuffer_AppendString_char_int64(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_StringBuffer_ctor_Scaleform_String_Scaleform_MemoryHeap(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  argument1[5] = argument3;
  argument1[3] = 0x200;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(argument1), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return argument1;
}
}   // namespace ns_Scaleform_StringBuffer_ctor_Scaleform_String_Scaleform_MemoryHeap

// @f4 0x142122f90
namespace ns_Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap {
// src: PC_PDB_2019 0x142122f90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { class MemoryHeap; }

namespace Scaleform {
class StringBuffer
{
public:
    StringBuffer(Scaleform::MemoryHeap*);

    void* pData;   // 00 char*
    unsigned __int64 Size;   // 08
    unsigned __int64 BufferSize;   // 10
    unsigned __int64 GrowSize;   // 18
    bool LengthIsSize;   // 20
    void* pHeap;   // 28 Scaleform::MemoryHeap*
};
}


Scaleform::StringBuffer::StringBuffer(Scaleform::MemoryHeap* pheap)
    : pData(0), Size(0), BufferSize(0), GrowSize((unsigned __int64)0x200), LengthIsSize(false), pHeap((void*)pheap)
{
}
}   // namespace ns_Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap

// @f4 0x142122fb0
namespace ns_Scaleform_StringBuffer_ctor_char_Scaleform_MemoryHeap {
namespace Scaleform
{
class MemoryHeap;

class StringBuffer
{
public:
    StringBuffer(const char* data, MemoryHeap* pheap);
    void Resize(unsigned __int64 _size);

    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x142122fb0
StringBuffer::StringBuffer(const char* data, MemoryHeap* pheap)
    : pData(0)
    , Size(0)
    , BufferSize(0)
    , GrowSize(512)
    , LengthIsSize(false)
    , pHeap(pheap)
{
    const char* pstr = data ? data : "";
    unsigned __int64 len = strlen(pstr);
    Resize(len);
    memcpy(pData, pstr, len);
}
}
}   // namespace ns_Scaleform_StringBuffer_ctor_char_Scaleform_MemoryHeap

// @f4 0x142123030
namespace ns_Scaleform_StringBuffer_ctor_char_u_int64_Scaleform_MemoryHeap {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    __int64 m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
};

void Scaleform_StringBuffer_AppendString_char_int64(Object*, void*, void*, void*);

void* Scaleform_StringBuffer_ctor_char_u_int64_Scaleform_MemoryHeap(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m18 = 0x200;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = apArg4;
    Scaleform_StringBuffer_AppendString_char_int64(apArg1, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace ns_Scaleform_StringBuffer_ctor_char_u_int64_Scaleform_MemoryHeap

// @f4 0x142123070
namespace ns_Scaleform_StringBuffer_ctor_wchar_t_Scaleform_MemoryHeap {
extern uint8_t string_1912[];
extern void Scaleform_UTF8Util_EncodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetEncodeStringSize(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

uint64_t * Scaleform_StringBuffer_ctor_wchar_t_Scaleform_MemoryHeap(uint64_t *argument1,uint8_t *argument2,uint64_t argument3)
{
  uint64_t value1;
  uint8_t *value2;

  argument1[3] = 0x200;
  argument1[5] = argument3;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  value2 = (uint8_t *)string_1912;
  if (argument2 != (uint8_t *)0x0) {
    value2 = argument2;
  }
  value1 = Scaleform_UTF8Util_GetEncodeStringSize((uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value1));
  Scaleform_UTF8Util_EncodeString((uint64_t)(*argument1), (uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  return argument1;
}
}   // namespace ns_Scaleform_StringBuffer_ctor_wchar_t_Scaleform_MemoryHeap

// @f4 0x1421230e0
namespace ns_Scaleform_StringBuffer_ctor_u_int64_Scaleform_MemoryHeap {
struct HashTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t capacity;
    uint8_t unk20;
    uint8_t pad21[7];
    void* unk28;
};

uint8_t Scaleform_Alg_UpperBit(uint32_t value);

HashTable* Scaleform_StringBuffer_ctor_u_int64_Scaleform_MemoryHeap(HashTable* table, uint64_t count, void* allocator)
{
    table->capacity = 0x200;
    table->unk28 = allocator;
    table->unk00 = 0;
    table->unk08 = 0;
    table->unk10 = 0;
    table->unk20 = 0;

    if (count <= 0x10)
    {
        table->capacity = 0x10;
        return table;
    }

    uint8_t shift = Scaleform_Alg_UpperBit((uint32_t)(count - 1));
    int64_t rounded = (int64_t)(1 << shift);
    if (rounded == (int64_t)count)
        rounded = (int64_t)count;
    table->capacity = (uint64_t)rounded;
    return table;
}
}   // namespace ns_Scaleform_StringBuffer_ctor_u_int64_Scaleform_MemoryHeap

// @f4 0x142123160
namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap {
extern long Scaleform_String_NullData_RefCount;
extern uint64_t Scaleform_String_NullData;

struct StringDH
{
    void* pData;
    void* pHeap;

    StringDH* Scaleform_StringDH_ctor_Scaleform_MemoryHeap(void* pheap);
};

StringDH* StringDH::Scaleform_StringDH_ctor_Scaleform_MemoryHeap(void* pheap)
{
    pHeap = pheap;
    _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
    uintptr_t dataBits = (uintptr_t)&Scaleform_String_NullData;
    StringDH* result = this;
    pData = (void*)(dataBits | 2);
    return result;
}
}   // namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap

// @f4 0x142123190
namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_Scaleform_String_InitStruct_u_int64 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(uint64_t size, uint64_t flags);
};

struct StringData
{
    uint64_t Size;
    volatile int32_t RefCount;
    char Data[1];
};


}

extern Scaleform::StringData Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

namespace Scaleform
{
class String
{
public:
    struct InitStruct
    {
        virtual void Slot0() const;
        virtual void InitString(char* buffer, uint64_t size) const = 0;
    };

    struct NoConstructor
    {
    };

    String(NoConstructor)
    {
    }

    uintptr_t HeapTypeBits;
};

class StringDH : public String
{
public:
    StringDH(MemoryHeap* pheap, const InitStruct& src, uint64_t size);

    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x142123190
StringDH::StringDH(MemoryHeap* pheap, const InitStruct& src, uint64_t size)
    : String(NoConstructor()), pHeap(pheap)
{
    StringData* data;
    if (size == 0)
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        data = &Scaleform_String_NullData;
    }
    else
    {
        data = (StringData*)pheap->Alloc(size + 0x10, 0);
        data->Data[size] = 0;
        data->RefCount = 1;
        data->Size = size;
    }
    HeapTypeBits = (uintptr_t)data | 2;
    src.InitString(((StringData*)(HeapTypeBits & ~(uintptr_t)3))->Data, size);
}
}
}   // namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_Scaleform_String_InitStruct_u_int64

// @f4 0x142123220
namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char_char_char {
struct StringPartsResult
{
    void* encodedBuffer;
    void* owner;
};

extern void* Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

void* Scaleform_String_AllocDataCopy2(StringPartsResult* result, void* owner, size_t totalLength, uint32_t flags,
                    const char* first, size_t firstLength, const char* second, size_t secondLength);

StringPartsResult* Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char_char_char(StringPartsResult* result, void* owner,
                                            const char* first, const char* second, const char* third)
{
    result->encodedBuffer = &Scaleform_String_NullData;
    _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);

    size_t firstLength = first ? strlen(first) : 0;
    size_t secondLength = second ? strlen(second) : 0;
    size_t thirdLength = third ? strlen(third) : 0;

    void* buffer = Scaleform_String_AllocDataCopy2(result, owner, firstLength + secondLength + thirdLength, 0,
                                 first, firstLength, second, secondLength);
    memcpy((char*)buffer + secondLength + (firstLength + 12), third, thirdLength);

    void* encoded = (void*)((uintptr_t)buffer | 2);
    result->owner = owner;
    result->encodedBuffer = encoded;
    return result;
}
}   // namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char_char_char

// @f4 0x142123320
namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char {
namespace Scaleform {

// src: PDB 1.10.155
class MemoryHeap {
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

struct NoConstructor {};

struct StringDataDesc {
    unsigned __int64 Size;
    volatile long RefCount;
    char Data[1];
};

struct String {
    String(const NoConstructor&) {}
    union {
        StringDataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

struct Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char : String {
    Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char(MemoryHeap* pheap, const char* pdata);
    MemoryHeap* pHeap;
};

}  // namespace Scaleform

extern unsigned char Scaleform_String_NullData[];
extern volatile long Scaleform_String_NullData_RefCount;
extern "C" void* memcpy(void* dest, const void* src, unsigned __int64 count);

// Builds a reference-counted or heap-allocated string payload and tags the low bits of its handle.
Scaleform::Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char::Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char(MemoryHeap* pheap, const char* pdata)  // src: PC_PDB_2019 0x142123320
    : String(NoConstructor())
{
    unsigned __int64 size = pdata != nullptr ? strlen(pdata) : 0;
    pHeap = pheap;

    StringDataDesc* pdesc;
    if (size == 0) {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        pdesc = (StringDataDesc*)Scaleform_String_NullData;
    } else {
        pdesc = (StringDataDesc*)pheap->Alloc_2(size + 16, nullptr);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size;
    }
    memcpy(pdesc->Data, pdata, size);
    pData = pdesc;
    HeapTypeBits |= 2;
}
}   // namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char

// @f4 0x1421233d0
namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char_u_int64 {
namespace Scaleform {
class AllocInfo;
class MemoryHeap {
    const void* const* methods;
public:
    void* Alloc(size_t size,const AllocInfo* info) {
        typedef void* (*Allocate)(MemoryHeap*,size_t,const AllocInfo*);
        return reinterpret_cast<Allocate>(const_cast<void*>(methods[10]))(this,size,info);
    }
};
class String {
public:
    struct DataDesc {size_t Size;volatile long RefCount;char Data[1];};
    struct NoConstructor {};
    union {DataDesc* pData;uintptr_t HeapTypeBits;};
protected:String(const NoConstructor&) {}
};
class StringDH:public String {
public:
    MemoryHeap* pHeap;
    StringDH(MemoryHeap* heap,const char* source,size_t size);
};
}
extern Scaleform::String::DataDesc Scaleform_String_NullData;
// src: PC_PDB_2019 0x1421233d0
Scaleform::StringDH::StringDH(MemoryHeap* heap,const char* source,size_t size):String(NoConstructor()),pHeap(heap) {
    DataDesc* data;
    if(size==0){
        _InterlockedExchangeAdd(&Scaleform_String_NullData.RefCount,1);
        data=&Scaleform_String_NullData;
    } else {
        data=static_cast<DataDesc*>(heap->Alloc(sizeof(DataDesc)+size,0));
        data->Data[size]=0;
        data->RefCount=1;
        data->Size=size;
    }
    memcpy(data->Data,source,size);
    HeapTypeBits=reinterpret_cast<uintptr_t>(data)|2;
}
}   // namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_char_u_int64

// @f4 0x142123470
namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_wchar_t {
extern void* Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

void Scaleform_String_operator_assign_wchar_t(void* object, void* arg);

struct Object
{
    void* vftable;
    void* unk08;
};

Object* Scaleform_StringDH_ctor_Scaleform_MemoryHeap_wchar_t(Object* object, void* arg, void* extra)
{
    object->vftable = &Scaleform_String_NullData;
    long oldValue = 1;
    _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, oldValue);
    object->unk08 = arg;
    if (extra != 0)
        Scaleform_String_operator_assign_wchar_t(object, extra);
    return object;
}
}   // namespace ns_Scaleform_StringDH_ctor_Scaleform_MemoryHeap_wchar_t

// @f4 0x1421234b0
namespace ns_Scaleform_StringLH_ctor_Scaleform_String_InitStruct_u_int64 {
namespace Scaleform {
class MemoryHeap {
public:
    void** vtable;
    MemoryHeap* GetAllocHeap(const void* address) {
        typedef MemoryHeap* (*GetHeapFn)(MemoryHeap*, const void*);
        return reinterpret_cast<GetHeapFn>(vtable[15])(this, address);
    }
    void* Alloc(uint64_t size, const void* info) {
        typedef void* (*AllocFn)(MemoryHeap*, uint64_t, const void*);
        return reinterpret_cast<AllocFn>(vtable[10])(this, size, info);
    }
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile long RefCount;
        char Data[1];
    };
    struct InitStruct {
        virtual ~InitStruct();
        virtual void InitString(char* data, uint64_t size) const = 0;
    };
    struct NoConstructor {};
    union { DataDesc* pData; uintptr_t HeapTypeBits; };
protected:
    String(const NoConstructor&) {}
};
class StringLH : public String {
public:
    StringLH(const InitStruct& src, uint64_t size);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern Scaleform::String::DataDesc Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;
// src: PC_PDB_2019 0x1421234b0
Scaleform::StringLH::StringLH(const InitStruct& src, uint64_t size)
    : String(NoConstructor())
{
    MemoryHeap* heap = ns_Scaleform_StringLH_ctor_Scaleform_String_InitStruct_u_int64::Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
    DataDesc* descriptor;
    if (!size) {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        descriptor = &Scaleform_String_NullData;
    } else {
        descriptor = static_cast<DataDesc*>(heap->Alloc(size + sizeof(DataDesc), 0));
        descriptor->Data[size] = 0;
        descriptor->RefCount = 1;
        descriptor->Size = size;
    }
    HeapTypeBits = reinterpret_cast<uintptr_t>(descriptor) | 1;
    src.InitString(reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3))->Data, size);
}
}   // namespace ns_Scaleform_StringLH_ctor_Scaleform_String_InitStruct_u_int64

// @f4 0x142123550
namespace ns_Scaleform_StringLH_ctor_char {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(uint64_t size, uint64_t flags);
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

struct StringData
{
    uint64_t Size;
    volatile int32_t RefCount;
    char Data[1];
};
}

extern Scaleform::StringData Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class String
{
public:
    struct NoConstructor
    {
    };

    String(NoConstructor)
    {
    }

    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
public:
    StringLH(const char* pdata);
};

// src: PC_PDB_2019 0x142123550
StringLH::StringLH(const char* pdata) : String(NoConstructor())
{
    uint64_t length = pdata ? strlen(pdata) : 0;
    MemoryHeap* heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
    StringData* data;
    if (length == 0)
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        data = &Scaleform_String_NullData;
    }
    else
    {
        data = static_cast<StringData*>(heap->Alloc(length + 0x10, 0));
        data->Data[length] = 0;
        data->RefCount = 1;
        data->Size = length;
    }
    memcpy(data->Data, pdata, length);
    HeapTypeBits = reinterpret_cast<uintptr_t>(data) | 1;
}
}
}   // namespace ns_Scaleform_StringLH_ctor_char

// @f4 0x142123610
namespace ns_Scaleform_StringLH_ctor_char_u_int64 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap {
public:
    struct AllocInfo;
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* Realloc(void* p, UPInt newSize);
    virtual void Free(void* p);
    virtual void FreeAutoHeap(void* p);
    virtual void GetUserData();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class String;
class String {
public:
    struct NoConstructor {};
    struct DataDesc {
        UPInt Size;
        volatile long RefCount;
        char Data[1];
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    };
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    String(const NoConstructor&) {}

    static DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
    static DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize) {
        DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
        memcpy(pdesc->Data, pdata, copySize);
        return pdesc;
    }

    void SetDataLcl(DataDesc* pdesc) { HeapTypeBits = (UPInt)pdesc | HT_Local; }

    union {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern String::DataDesc Scaleform_String_NullData;
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize) {
        DataDesc* pdesc;
        if (size == 0) {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }
class StringLH : public String {
public:
    StringLH(const char* pdata, UPInt size);
};

// src: PC_PDB_2019 0x142123610
StringLH::StringLH(const char* pdata, UPInt size) : String(NoConstructor())
{
    DataDesc* pdesc = AllocData(Scaleform_Memory_pGlobalHeap->GetAllocHeap(this), size, 0);
    memcpy(pdesc->Data, pdata, size);
    SetDataLcl(pdesc);
}

}
}   // namespace ns_Scaleform_StringLH_ctor_char_u_int64

// @f4 0x1421236b0
namespace ns_Scaleform_StringLH_ctor_wchar_t {
extern void *Scaleform_String_NullData;
extern long Scaleform_String_NullData_RefCount;

void Scaleform_String_operator_assign_wchar_t();

struct UnkObject {
    void *vftable;
};

UnkObject *Scaleform_StringLH_ctor_wchar_t(UnkObject *object, void *tag)
{
    object->vftable = &Scaleform_String_NullData;
    _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
    if (tag != 0)
        Scaleform_String_operator_assign_wchar_t();
    return object;
}
}   // namespace ns_Scaleform_StringLH_ctor_wchar_t

// @f4 0x1421236f0
namespace ns_Scaleform_StringLH_ctor_void {
extern long Scaleform_String_NullData_RefCount;
extern void* Scaleform_String_NullData;

struct RefCountedHandle
{
    uint64_t value;
};

RefCountedHandle* Scaleform_StringLH_ctor_void(RefCountedHandle* result)
{
    _InterlockedExchangeAdd((long*)&Scaleform_String_NullData_RefCount, 1);
    result->value = (uint64_t)((uintptr_t)&Scaleform_String_NullData | 1);
    return result;
}
}   // namespace ns_Scaleform_StringLH_ctor_void

// @f4 0x142123710
namespace ns_Scaleform_StringBuffer_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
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
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_StringBuffer_dtor(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        Scaleform_Memory_pGlobalHeap->unknown060(data);
}
}   // namespace ns_Scaleform_StringBuffer_dtor

// @f4 0x142123730
namespace ns_Scaleform_String_operator_assign_Scaleform_String {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142123730
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};
}
namespace Scaleform {
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift   = (sizeof(UPInt)*8 - 1)
    };
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    AddRef()
        {
            AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, 1);
        }
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
        static UPInt GetLengthFlagBit()     { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt       GetSize() const         { return Size & ~GetLengthFlagBit() ; }
        UPInt       GetLengthFlag()  const  { return Size & GetLengthFlagBit(); }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline HeapType    GetHeapType() const { return (HeapType) (HeapTypeBits & HT_Mask); }
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
    inline void        SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }
    DataDesc*   AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                               const char* pdata, UPInt copySize);
public:
    MemoryHeap* GetHeap() const;
    void        operator =  (const String& src);
};
class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    MemoryHeap* GetHeap() const { return pHeap; }
};
}
namespace Scaleform {
MemoryHeap*    String::GetHeap() const
{
    MemoryHeap* pheap = 0;
    switch(GetHeapType())
    {
    case HT_Global:
        pheap = Memory::GetGlobalHeap();
        break;
    case HT_Local:
        pheap = Memory::GetHeapByAddress(this);
        break;
    case HT_Dynamic:
        pheap = ((const StringDH*)this)->GetHeap();
        break;
    default:;
    }
    return pheap;
}
void    String::operator = (const String& src)
{
    MemoryHeap* pheap = GetHeap();
    DataDesc*    psdata = src.GetData();
    DataDesc*    pdata = GetData();
    if (pheap == src.GetHeap())
    {
        SetData(psdata);
        psdata->AddRef();
    }
    else
    {
        SetData(AllocDataCopy1(pheap, psdata->GetSize(), psdata->GetLengthFlag(),
                               psdata->Data, psdata->GetSize()));
    }
    pdata->Release();
}
}
}   // namespace ns_Scaleform_String_operator_assign_Scaleform_String

// @f4 0x142123870
namespace ns_Scaleform_String_operator_assign_Scaleform_StringBuffer {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned int UInt32;

    struct AllocInfo;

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
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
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
    namespace Memory
    {
        inline MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    }

    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucsCharacter);
    }

    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap())
            : pData(0), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false), pHeap(pheap)
        {
        }
        ~StringBuffer()
        {
            if (pData)
                Scaleform_Memory_pGlobalHeap->Free(pData);
        }

        UPInt GetSize() const { return Size; }
        const char* ToCStr() const { return pData ? pData : ""; }

        void Reserve(UPInt size)
        {
            if (size >= BufferSize)
            {
                BufferSize = (size + 1 + GrowSize - 1) & ~(GrowSize - 1);
                if (!pData)
                    pData = (char*)pHeap->Alloc(BufferSize);
                else
                    pData = (char*)Scaleform_Memory_pGlobalHeap->Realloc(pData, BufferSize);
            }
        }
        void Resize(UPInt size)
        {
            Reserve(size);
            LengthIsSize = false;
            Size = size;
            if (pData)
                pData[Size] = 0;
        }
        void AppendChar(UInt32 ch)
        {
            char buff[8];
            UPInt origSize = GetSize();
            SPInt srcSize = 0;
            UTF8Util::EncodeChar(buff, &srcSize, ch);
            UPInt newSize = origSize + srcSize;
            Resize(newSize);
            memcpy(pData + origSize, buff, srcSize);
        }
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1)
        {
            if (!putf8str || !utf8StrSz)
                return;
            if (utf8StrSz == -1)
                utf8StrSz = (SPInt)strlen(putf8str);
            UPInt origSize = GetSize();
            UPInt newSize = origSize + utf8StrSz;
            Resize(newSize);
            memcpy(pData + origSize, putf8str, utf8StrSz);
        }

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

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
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }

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

        void operator=(const StringBuffer& src);
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

        static void EscapeSpecialHTML(const char* psrc, UPInt length, String* pescapedStr);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };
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

    inline String::DataDesc* String::AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize)
    {
        DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
        memcpy(pdesc->Data, pdata, copySize);
        return pdesc;
    }

    // src: PC_PDB_2019 0x142123870
    void String::operator=(const StringBuffer& src)
    {
        DataDesc* polddata = GetData();
        SetData(AllocDataCopy1(GetHeap(), src.GetSize(), 0, src.ToCStr(), src.GetSize()));
        polddata->Release();
    }

}
}   // namespace ns_Scaleform_String_operator_assign_Scaleform_StringBuffer

// @f4 0x142123970
namespace ns_Scaleform_String_operator_assign_char {
// src: PC_PDB_2019 0x142123970
namespace Scaleform {

class String
{
public:
    struct DataDesc;

    DataDesc* pData;    // 0x00

    void AssignString(const char* pstr, size_t len);
    void operator=(const char* pstr);
};

void String::operator=(const char* pstr)
{
    AssignString(pstr, pstr ? strlen(pstr) : 0);
}

}
}   // namespace ns_Scaleform_String_operator_assign_char

// @f4 0x1421239a0
namespace ns_Scaleform_String_operator_assign_wchar_t {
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

        void operator=(const wchar_t* pwstr);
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

    // src: PC_PDB_2019 0x1421239a0
    void String::operator=(const wchar_t* pwstr)
    {
        DataDesc* poldData = GetData();
        UPInt size = pwstr ? (UPInt)UTF8Util::GetEncodeStringSize(pwstr) : 0;
        DataDesc* pnewData = AllocData(GetHeap(), size, 0);
        UTF8Util::EncodeString(pnewData->Data, pwstr);
        SetData(pnewData);
        poldData->Release();
    }
}
}   // namespace ns_Scaleform_String_operator_assign_wchar_t

// @f4 0x142123ab0
namespace ns_Scaleform_StringBuffer_operator_assign_Scaleform_StringBuffer {
extern uint8_t string_2[];
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_operator_assign_Scaleform_StringBuffer(uint64_t *argument1,uint64_t *argument2)
{
  uint8_t *value1;

  argument1[5] = argument2[5];
  argument1[3] = argument2[3];
  Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(argument2[1]));
  value1 = (uint8_t *)string_2;
  if ((uint8_t *)*argument2 != (uint8_t *)0x0) {
    value1 = (uint8_t *)*argument2;
  }
  memcpy((void *)(*argument1), (const void *)(value1), (size_t)(argument2[1]));
  *(uint8_t *)(argument1 + 4) = *(uint8_t *)(argument2 + 4);
  return;
}
}   // namespace ns_Scaleform_StringBuffer_operator_assign_Scaleform_StringBuffer

// @f4 0x142123b10
namespace ns_Scaleform_StringBuffer_operator_assign_Scaleform_String {
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_operator_assign_Scaleform_String(uint64_t *argument1,uint64_t *argument2)
{
  Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  memcpy((void *)(*argument1), (const void *)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (size_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return;
}
}   // namespace ns_Scaleform_StringBuffer_operator_assign_Scaleform_String

// @f4 0x142123b70
namespace ns_Scaleform_StringBuffer_operator_assign_char {
extern char string_2;

struct StringBuilder
{
    char* data;
};

void Scaleform_StringBuffer_Resize(StringBuilder* self, size_t length);

void Scaleform_StringBuffer_operator_assign_char(StringBuilder* self, const char* text)
{
    const char* source = text ? text : &string_2;
    size_t length = strlen(source);
    Scaleform_StringBuffer_Resize(self, length);
    memcpy(self->data, source, length);
}
}   // namespace ns_Scaleform_StringBuffer_operator_assign_char

// @f4 0x142123bd0
namespace ns_Scaleform_StringBuffer_operator_assign_wchar_t {
extern uint8_t string_1912[];
extern void Scaleform_UTF8Util_EncodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetEncodeStringSize(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_operator_assign_wchar_t(uint64_t *argument1,uint8_t *argument2)
{
  uint64_t value1;
  uint8_t *value2;

  value2 = (uint8_t *)string_1912;
  if (argument2 != (uint8_t *)0x0) {
    value2 = argument2;
  }
  value1 = Scaleform_UTF8Util_GetEncodeStringSize((uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  Scaleform_StringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value1));
  Scaleform_UTF8Util_EncodeString((uint64_t)(*argument1), (uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  return;
}
}   // namespace ns_Scaleform_StringBuffer_operator_assign_wchar_t

// @f4 0x142123c50
namespace ns_Scaleform_String_operator_add_Scaleform_String {
void Scaleform_String_ctor_Scaleform_String(void*, void*, void*);
void Scaleform_String_operator_add_assign(void*, void*);

void* Scaleform_String_operator_add_Scaleform_String(void* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_String_ctor_Scaleform_String(apArg2, apArg1, apArg3);
    Scaleform_String_operator_add_assign(apArg2, apArg3);
    return apArg2;
}
}   // namespace ns_Scaleform_String_operator_add_Scaleform_String

// @f4 0x142123c90
namespace ns_Scaleform_String_operator_add_char {
extern uint8_t string_2[];
extern void Scaleform_String_ctor_Scaleform_String(uint64_t, uint64_t);
extern void Scaleform_String_AppendString_char_int64(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_String_operator_add_char(uint64_t argument1,uint64_t argument2,uint8_t *argument3)
{
  uint8_t *value1;

  Scaleform_String_ctor_Scaleform_String((uint64_t)(argument2), (uint64_t)(argument1));
  value1 = (uint8_t *)string_2;
  if (argument3 != (uint8_t *)0x0) {
    value1 = argument3;
  }
  Scaleform_String_AppendString_char_int64((uint64_t)(argument2), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
  return argument2;
}
}   // namespace ns_Scaleform_String_operator_add_char

// @f4 0x142123ce0
namespace ns_Scaleform_String_operator_add_assign {
// Scaleform_String_operator_add_assign: 241 bytes.
// Real name (PC_PDB_2019): Scaleform::String::operator+=
// Declaration: void Scaleform::String::operator+=(Scaleform::String const& src)
// Decorated: ??YString@Scaleform@@QEAAXAEBV01@@Z
// Original source file: Scaleform/Kernel/SF_String.cpp
// Tag it: // src: PC_PDB_2019 0x142123ce0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142123ce0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform GFx SDK (MemoryHeap virtual interface; only the slots used here are named)
class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* ptr);
    virtual void Unknown13();
    virtual void Unknown14();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

const UPInt String_LengthIsSize = (UPInt)1 << 63;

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
        UPInt Size;
        volatile long RefCount;
        char Data[1];

        UPInt GetSize() const { return Size & ~String_LengthIsSize; }
        UPInt GetLengthFlag() const { return Size & String_LengthIsSize; }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    void operator+=(const String& src);

protected:
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                             const char* pdata1, UPInt size1, const char* pdata2, UPInt size2);

    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
    void SetData(DataDesc* pdesc) { HeapType ht = GetHeapType(); pData = pdesc; HeapTypeBits |= ht; }
    MemoryHeap* GetHeap() const;

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

// String with its own heap pointer (HT_Dynamic).
class StringDH : public String
{
public:
    MemoryHeap* pHeap;
};

inline MemoryHeap* String::GetHeap() const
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
        heap = ((const StringDH*)this)->pHeap;
        break;
    }
    return heap;
}

// src: PC_PDB_2019 0x142123ce0
void String::operator+=(const String& src)
{
    DataDesc* pdata = GetData();
    DataDesc* psrcData = src.GetData();
    UPInt lsize = pdata->GetSize();
    UPInt srcSize = psrcData->GetSize();
    UPInt lengthIsSize = psrcData->Size & pdata->Size & String_LengthIsSize;

    SetData(AllocDataCopy2(GetHeap(), lsize + srcSize, lengthIsSize, pdata->Data, lsize, psrcData->Data, srcSize));
    pdata->Release();
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_String_operator_add_assign

// @f4 0x142123df0
namespace ns_Scaleform_String_AllocData {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class MemoryHeap
{
public:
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
    virtual void* unknown050(uint64_t size, uint32_t flags);
};

struct String
{
    struct DataDesc
    {
        uint64_t sizeAndFlags;
        uint32_t refCount;
        uint8_t chars[1];
    };
};

}

extern long Scaleform_String_NullData_RefCount;
extern Scaleform::String::DataDesc Scaleform_String_NullData;

Scaleform::String::DataDesc* Scaleform_String_AllocData(Scaleform::String* object, Scaleform::MemoryHeap* heap, uint64_t count, uint64_t flags)
{
    if (count == 0)
    {
        _InterlockedExchangeAdd(&Scaleform_String_NullData_RefCount, 1);
        return &Scaleform_String_NullData;
    }
    Scaleform::String::DataDesc* data = (Scaleform::String::DataDesc*)heap->unknown050(count + 0x10, 0);
    data->chars[count] = 0;
    data->refCount = 1;
    data->sizeAndFlags = count | flags;
    return data;
}
}   // namespace ns_Scaleform_String_AllocData

// @f4 0x142123e60
namespace ns_Scaleform_String_AllocDataCopy1 {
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

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);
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

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

    protected:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
        {
            String::DataDesc* pdesc;
            if (size == 0)
            {
                Scaleform_String_NullData.AddRef();
                return &Scaleform_String_NullData;
            }
            pdesc = static_cast<DataDesc*>(pheap->Alloc(sizeof(DataDesc) + size));
            pdesc->Data[size] = 0;
            pdesc->RefCount = 1;
            pdesc->Size = size | lengthIsSize;
            return pdesc;
        }

        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

        // String::NullData
        static DataDesc Scaleform_String_NullData;

    public:

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// src: PC_PDB_2019 0x142123e60
Scaleform::String::DataDesc* Scaleform::String::AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize)
{
    String::DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata, copySize);
    return pdesc;
}
}   // namespace ns_Scaleform_String_AllocDataCopy1

// @f4 0x142123ee0
namespace ns_Scaleform_String_AllocDataCopy2 {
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

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

    protected:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
        {
            String::DataDesc* pdesc;
            if (size == 0)
            {
                Scaleform_String_NullData.AddRef();
                return &Scaleform_String_NullData;
            }
            pdesc = static_cast<DataDesc*>(pheap->Alloc(sizeof(DataDesc) + size));
            pdesc->Data[size] = 0;
            pdesc->RefCount = 1;
            pdesc->Size = size | lengthIsSize;
            return pdesc;
        }

        DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt copySize1, const char* pdata2, UPInt copySize2);

        // String::NullData
        static DataDesc Scaleform_String_NullData;

    public:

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

// src: PC_PDB_2019 0x142123ee0
Scaleform::String::DataDesc* Scaleform::String::AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt copySize1, const char* pdata2, UPInt copySize2)
{
    String::DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata1, copySize1);
    memcpy(pdesc->Data + copySize1, pdata2, copySize2);
    return pdesc;
}
}   // namespace ns_Scaleform_String_AllocDataCopy2

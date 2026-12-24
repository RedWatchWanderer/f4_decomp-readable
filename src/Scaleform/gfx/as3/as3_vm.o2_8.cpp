// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x142080150
namespace ns_Scaleform_GFx_AS3_Traits_Alloc {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10(int, void*);
};


void Scaleform_GFx_AS3_Traits_Alloc(Object* apArg1)
{
    int tmp;
    Object2* value = apArg1->m80;
    int value2 = apArg1->m68;
    tmp = 0x151;
    value->m30->vf10(value2, &tmp);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_Alloc

// @f4 0x1420801d0
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_AllocPage {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
struct AllocInfo;

class MemoryHeap
{
public:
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
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

namespace Alg {
template <class T> inline T Max(const T a, const T b) { return (a < b) ? b : a; }
}

namespace GFx { namespace AS3 {

class Value
{
public:
    char data[0x20];
};

class VRFBase
{
public:
    char pad00[0x10];
};

class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
        UInt16 CurrPos;
        UInt16 PageSize;
        UInt16 ReservedNum;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];
    };

private:
    Page* AllocPage(UInt16 pageSize);

public:
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

}}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x1420801d0
ValueRegisterFile::Page* ValueRegisterFile::AllocPage(UInt16 pageSize)
{
    if (pageSize > MaxAllocatedPageSize)
        MaxAllocatedPageSize = ((pageSize + 64) / 64) * 64;
    else
        MaxAllocatedPageSize = Alg::Max<UInt16>(64, MaxAllocatedPageSize);
    const UInt16 size = MaxAllocatedPageSize;
    Page* page = (Page*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page) + sizeof(Value) * (size - 1) + sizeof(UInt16) * size);
    page->PageSize = size;
    page->ReservedNum = 0;
    page->CurrPos = 0;
    page->pCurrent = 0;
    return page;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_AllocPage

// @f4 0x142080250
namespace ns_Scaleform_GFx_AS3_ValueStack_AllocPage {
namespace Scaleform
{
    class AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void* AllocAutoHeap(const void* apAddress, size_t auiSize, const AllocInfo* apInfo);
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                uint32_t Flags;
                void* Bonus;
                void* value[2];
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pReserved;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page
                {
                    unsigned short ReservationNum;
                    unsigned short PageSize;
                    Value* pFirst;
                    Value* pCurrent;
                    Page* pNext;
                    Page* pPrev;
                    Value Values[1];
                };

                Page* pCurrentPage;
                Page* pReserved;

            private:
                Page* AllocPage(unsigned short pageSize);
            };
        }
    }
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142080250
ValueStack::Page* ValueStack::AllocPage(unsigned short pageSize)
{
    unsigned short size = 64;
    if (size < pageSize)
        size = pageSize;
    Page* page = static_cast<Page*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page) + sizeof(Value) * (size - 1), 0));
    page->PageSize = size;
    page->ReservationNum = 0;
    return page;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_AllocPage

// @f4 0x142080360
namespace ns_Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx { namespace AS3 { namespace Abc
    {
        class MethodBodyInfo
        {
        public:
            class ExceptionInfo
            {
            public:
                unsigned long from;
                unsigned long to;
                unsigned long target;
                unsigned long exc_type_ind;
                unsigned long var_name_ind;
            };
        };
    } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void ConstructArray(void* p, UPInt count, const T* source)
        {
            memcpy(p, source, count * sizeof(T));
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142080360
        void Append(const T other[], UPInt count)
        {
            if (count)
            {
                UPInt size = this->Size;
                BaseType::ResizeNoConstruct(this, size + count);
                Allocator::ConstructArray(this->Data + size, count, other);
            }
        }
    };

    typedef GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo ExceptionInfo;
    template void ArrayData<ExceptionInfo, AllocatorLH_POD<ExceptionInfo, 338>, ArrayDefaultPolicy>::Append(const ExceptionInfo other[], UPInt count);
}
}   // namespace ns_Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64

// @f4 0x142080400
namespace ns_Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Value_u_int64 {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Value_u_int64(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  int64_t value1;

  if (argument3 != 0) {
    value1 = argument1[1];
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument3 + value1));
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray((uint64_t)(value1 * 0x20 + *argument1), (uint64_t)(argument3), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Value_u_int64

// @f4 0x142080500
namespace ns_Scaleform_ArrayDataDH_Append_Scaleform_GFx_AS3_Value_u_int64 {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_Append_Scaleform_GFx_AS3_Value_u_int64(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  int64_t value1;

  if (argument3 != 0) {
    value1 = argument1[1];
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument3 + value1));
    Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray((uint64_t)(value1 * 0x20 + *argument1), (uint64_t)(argument3), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_Append_Scaleform_GFx_AS3_Value_u_int64

// @f4 0x142080610
namespace ns_Scaleform_Render_Matrix2x4_float_AppendScaling {
struct Object {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
};

Object* Scaleform_Render_Matrix2x4_float_AppendScaling(Object* matrix, float scaleRow0, float scaleRow1)
{
    matrix->m00 *= scaleRow0;
    matrix->m01 *= scaleRow0;
    matrix->m02 *= scaleRow0;
    matrix->m03 *= scaleRow0;
    matrix->m10 *= scaleRow1;
    matrix->m11 *= scaleRow1;
    matrix->m12 *= scaleRow1;
    matrix->m13 *= scaleRow1;
    return matrix;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_AppendScaling

// @f4 0x142080680
namespace ns_Scaleform_Render_Matrix2x4_float_AppendTranslation {
int64_t Scaleform_Render_Matrix2x4_float_AppendTranslation(int64_t argument1,float argument2,float argument3)
{
  *(float *)(argument1 + 0xc) = argument2 + *(float *)(argument1 + 0xc);
  *(float *)(argument1 + 0x1c) = argument3 + *(float *)(argument1 + 0x1c);
  return argument1;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_AppendTranslation

// @f4 0x1420806a0
namespace ns_Scaleform_GFx_AS3_Class_ApplyTypeArgs {
// src: PC_PDB_2019 0x1420806a0
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Class {
public:
    virtual class Scaleform::GFx::AS3::Class & ApplyTypeArgs(unsigned int, class Scaleform::GFx::AS3::Value const *);
};
}
}
}

class Scaleform::GFx::AS3::Class & Scaleform::GFx::AS3::Class::ApplyTypeArgs(unsigned int, class Scaleform::GFx::AS3::Value const *)
{
    return *this;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_ApplyTypeArgs

// @f4 0x1420806b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML {
struct RefCounted;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct ItemArray {
    Object** items;
    uint64_t count;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ItemArray array;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(ItemArray* array, ItemArray* array2, uint64_t minCount);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML(Container* container, Object* object)
{
    if (object != 0) {
        object->flags = (object->flags + 1) & 0x8fbfffff;
    }

    uint64_t minCount = container->array.count + 1;
    ItemArray* array = &container->array;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(array, array, minCount);

    Object** slot = &array->items[array->count - 1];
    if (slot != 0) {
        *slot = object;
        if (object != 0) {
            object->flags = (object->flags + 1) & 0x8fbfffff;
        }
    }

    if (object != 0 && (reinterpret_cast<uintptr_t>(object) & 1) == 0) {
        uint32_t flags = object->flags;
        if ((flags & 0x3fffff) != 0) {
            object->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x142080ce0
namespace ns_Scaleform_GFx_AS3_AsString_Scaleform_GFx_AS3_Abc_NamespaceKind {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc
{

enum NamespaceKind
{
    NS_Public = 0,
    NS_Protected = 1,
    NS_StaticProtected = 2,
    NS_Private = 3,
    NS_Explicit = 4,
    NS_PackageInternal = 5
};

}

// Text of a namespace kind; Scaleform::GFx::AS3::AsString uses it to print a namespace value.
const char* AsString(Abc::NamespaceKind kind)
{
    switch (kind)
    {
    case Abc::NS_Public:
        return "public";
    case Abc::NS_Protected:
        return "protected";
    case Abc::NS_StaticProtected:
        return "static protected";
    case Abc::NS_Private:
        return "private";
    case Abc::NS_Explicit:
        return "explicit";
    case Abc::NS_PackageInternal:
        return "package internal";
    }
    return "Invalid Namespace type";
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_AsString_Scaleform_GFx_AS3_Abc_NamespaceKind

// @f4 0x142080d50
namespace ns_Scaleform_GFx_AS3_VM_AsString {
struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inner inner;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    Holder* holder;
};

extern "C" void Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(void* self, void** out, void* arg);

void* Scaleform_GFx_AS3_VM_AsString(Outer* self, void** out, void* arg)
{
    Owner* owner = (Owner*)self->unk10;
    Holder* holder = owner->holder;
    Inner* inner = &holder->inner;
    void* result;
    *out = inner;
    ++inner->refCount;
    Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(arg, &result, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_AsString

// @f4 0x142080df0
namespace ns_Scaleform_HashSetBase_Assign_AS3_All {
// src: PC_PDB_2019 0x142080df0
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& str) const { return str->HashFlags; }
            };
        }
    }
}

typedef Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, unsigned long, Scaleform::GFx::AS3::ASStringNodePtrHashFunc> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 333>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Assign_AS3_All

// @f4 0x142080f20
namespace ns_Scaleform_GFx_MovieImpl_StickyVarNode_Assign {
struct RefTarget;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct Holder {
    uint64_t unk00;
    RefCounted* ptr;
    uint64_t unk10;
    uint8_t flag;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

void Scaleform_GFx_MovieImpl_StickyVarNode_Assign(Holder* dest, Holder* src)
{
    RefCounted* incoming = src->ptr;
    ++incoming->refCount;

    RefCounted* previous = dest->ptr;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)previous);

    dest->ptr = incoming;
    dest->flag = src->flag;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_StickyVarNode_Assign

// @f4 0x142080f70
namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_Assign {
struct RefTarget;

struct RefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Item
{
    uint64_t unk00;
    RefCounted* ref;
    uint8_t unk10[8];
    uint8_t flag;
    uint8_t unk19[7];
    uint64_t unk20;
    uint64_t unk28;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* dest, void* src);

void Scaleform_GFx_AS3_MovieRoot_StickyVarNode_Assign(Item* dest, Item* src)
{
    RefCounted* incoming = src->ref;
    ++incoming->refCount;

    RefCounted* previous = dest->ref;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)previous);

    dest->ref = incoming;
    dest->flag = src->flag;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&dest->unk20, &src->unk20);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_StickyVarNode_Assign

// @f4 0x142080fd0
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
};

namespace AS3 {
struct RefCountBaseGC {
    char pad00[0x20];
    unsigned int RefCount; // +0x20

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

struct WeakProxy {
    unsigned int UseCount; // +0x00

    void Release() {
        if (--UseCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    WeakProxy* VWeak;   // +0x08
    union {
        ASStringNode* VStr;
        RefCountBaseGC* VObj1;
        unsigned __int64 Raw10;
    }; // +0x10
    union {
        RefCountBaseGC* VObj2;
        unsigned __int64 Raw18;
    }; // +0x18

    int GetKind() const { return static_cast<int>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseInternal();

public:
    void Assign(const Value& other);
};

void Value::Assign(const Value& other) {
    if (&other == this) {
        return;
    }
    if (IsRefCounted()) {
        if (IsWeakRef()) {
            VWeak->Release();
            VWeak = 0;
            Flags &= ~0x21Fu;
            Raw10 = 0;
            Raw18 = 0;
        } else {
            ReleaseInternal();
        }
    }
    _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
    memcpy(this, &other, sizeof(Value));
    int k = GetKind();
    if (k > 9) {
        if (IsWeakRef()) {
            ++VWeak->UseCount;
            return;
        }
        switch (k) {
        case 10:
            ++VStr->RefCount;
            break;
        case 11: case 12: case 13: case 14: case 15:
            if (VObj1) VObj1->AddRef();
            break;
        case 16: case 17:
            if (VObj2) VObj2->AddRef();
            break;
        default:
            break;
        }
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value

// @f4 0x1420810c0
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(ASString const& v);

private:
    enum Kind
    {
        kString = 0xa,
        kStringStatic = 0xc,
        kLastPrimitive = 9
    };

    union Extra
    {
        unsigned long* counter;
        uint64_t bits;
    };

    union VU
    {
        VU() {}
        explicit VU(ASStringNode* p) : node(p) {}
        ASStringNode* node;
        volatile uint64_t words[2];
    };

    volatile unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420810c0
void Value::Assign(ASString const& v)
{
    const uint64_t zero = 0;
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & 0x1fu);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = Bonus.counter;
            if (--*counter == 0)
                Scaleform_Memory_pGlobalHeap->Free(counter);
            Flags &= 0xfffffde0u;
            Bonus.bits = zero;
            value.words[0] = zero;
            value.words[1] = zero;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }

    if (v.pNode == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(v.pNode->pManager) + 0x68))
    {
        VU scratch;
        const uint64_t tail = scratch.words[1];
        Flags &= 0xffffffecu;
        Flags |= kStringStatic;
        value.words[0] = 0;
        value.words[1] = tail;
    }
    else
    {
        Flags &= 0xffffffeau;
        Flags |= kString;
        value = VU(v.pNode);
        ++value.node->RefCount;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString

// @f4 0x142081180
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASStringNode {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(ASStringNode* v);

private:
    enum Kind
    {
        kString = 0xa,
        kStringStatic = 0xc,
        kLastPrimitive = 9
    };

    union Extra
    {
        unsigned long* counter;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(ASStringNode* p) : node(p) {}
        ASStringNode* node;
        uint64_t words[2];
    };

    volatile unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142081180
void Value::Assign(ASStringNode* v)
{
    const uint64_t zero = 0;
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & 0x1fu);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = Bonus.counter;
            if (--*counter == 0)
                Scaleform_Memory_pGlobalHeap->Free(counter);
            Flags &= 0xfffffde0u;
            Bonus.bits = zero;
            value.words[0] = zero;
            value.words[1] = zero;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }

    value = VU(v);

    if (v)
    {
        if (v == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(v->pManager) + 0x68))
        {
            value = VU(nullptr);
            Flags &= 0xffffffecu;
            Flags |= kStringStatic;
        }
        else
        {
            Flags &= 0xffffffeau;
            Flags |= kString;
            ++v->RefCount;
        }
    }
    else
    {
        Flags &= 0xffffffecu;
        Flags |= kStringStatic;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASStringNode

// @f4 0x142081240
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Class {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

struct RefCountBase {
    char pad00[0x20];
    unsigned int RefCount;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10,
        kObject = 13
    };

    struct VU {
        RefCountBase* VObj;
        void* VPad;
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    VU value;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                value.VObj = 0;
                value.VPad = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }

    void AssignObject(RefCountBase* p);
};

void Value::AssignObject(RefCountBase* p) {
    Release();
    Flags = (Flags & ~0x1Fu) | kObject;
    VU u;
    u.VObj = p;
    value = u;
    if (p) {
        p->AddRef();
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Class

// @f4 0x1420812d0
namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object {
// src: PC_PDB_2019 0x1420812d0
// Scaleform::GFx::AS3::Value::Assign(Object*) (Scaleform/GFx/AS3/AS3_All.cpp): releases the old value, then holds a
// counted reference to the object.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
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
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

// src: Scaleform SDK (GASRefCountBase: the collector's count and flags at +0x20)
class GASRefCountBase
{
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    char unk00[0x20];
    uint32_t RefCount;   // 20
};

// src: PC_PDB_2019 (AS3::Object, reduced)
class Object : public GASRefCountBase
{
};

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    enum KindType { kObject = 12 };

    // src: Scaleform SDK (Value::VU, the two-word value storage)
    union VU
    {
        VU() {}
        VU(Object* v) { VS._1.VObj = v; }

        struct
        {
            union { Object* VObj; void* VPtr; } _1;
            union { void* VPtr; } _2;
        } VS;
    };

    void Assign(Object* v);

    void Release() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = Bonus;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        Bonus = 0;
        value.VS._1.VPtr = 0;
        value.VS._2.VPtr = 0;
        kind = 0;
        weakRef = 0;
    }

    void SetKind(KindType k) { kind = k; }
    bool IsWeakRef() const { return weakRef != 0; }

    union
    {
        uint32_t Flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };

    WeakProxy* Bonus;   // 08
    VU value;           // 10
};

void Value::Assign(Object* v)
{
    Release();
    SetKind(kObject);
    value = v;
    if (v)
        v->AddRef();
}

}}  // GFx::AS3

}  // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object

// @f4 0x142081360
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_AssignAS3Obj {
struct DisplayObject;
struct VMAppDomain;

struct RefCountBaseGC
{
    uint8_t pad0[0x20];
    uint32_t RefCount;
};

struct AvmDisplayObj
{
    uint64_t base;
    volatile uintptr_t pAS3CollectiblePtr;
    DisplayObject* pAS3RawPtr;
    void* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    uint8_t Flags;

    void AssignAS3Obj(DisplayObject* pas3obj);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void AvmDisplayObj::AssignAS3Obj(DisplayObject* pas3obj)
{
    pAS3RawPtr = pas3obj;
    uintptr_t oldPtr = pAS3CollectiblePtr;
    if (oldPtr != 0)
    {
        if ((oldPtr & 1) != 0)
        {
            pAS3CollectiblePtr = oldPtr - 1;
        }
        else
        {
            RefCountBaseGC* oldObj = (RefCountBaseGC*)oldPtr;
            uint32_t count = oldObj->RefCount;
            if ((count & 0x3fffff) != 0)
            {
                oldObj->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldObj);
            }
        }
        pAS3CollectiblePtr = (uintptr_t)0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_AssignAS3Obj

// @f4 0x1420813c0
namespace ns_Scaleform_GFx_ASString_AssignNode {
struct RefTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct RefHolder
{
    RefTarget* target;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget* target);

void Scaleform_GFx_ASString_AssignNode(RefHolder* holder, RefTarget* incoming)
{
    ++incoming->refCount;
    RefTarget* previous = holder->target;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    holder->target = incoming;
}
}   // namespace ns_Scaleform_GFx_ASString_AssignNode

// @f4 0x142081400
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Value {
namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    unsigned RefCount;
};

struct VObject
{
    char pad[0x18];
    unsigned RefCount;
    char gap[4];
    unsigned Size;
};

struct Extra
{
    WeakProxy* pWeakProxy;
};

class Value
{
public:
    void AssignUnsafe(const Value& other);
    unsigned long Flags;
    Extra Bonus;
    VObject* str;
    VObject* obj;
};

// src: PC_PDB_2019 0x142081400
void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        _mm_prefetch((const char*)&other, _MM_HINT_T1);
        *this = other;
        unsigned long flags = Flags;
        int type = flags & 0x1f;
        if (type > 9)
        {
            if ((unsigned char)(flags >> 9) & 1)
            {
                ++Bonus.pWeakProxy->RefCount;
                return;
            }
            if (type != 10)
            {
                if (type <= 10)
                    return;
                VObject* node;
                if (type > 15)
                {
                    if (type > 17)
                        return;
                    node = obj;
                }
                else
                    node = str;
                if (node)
                {
                    node->Size = (node->Size + 1) & 0x8fbfffff;
                    return;
                }
            }
            else
                ++str->RefCount;
        }
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Value

// @f4 0x142081480
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString {
namespace Scaleform { namespace GFx {

struct ASStringManager
{
    char pad[0x68];
    char emptyNode[1];      // 0x68
};

class ASStringNode
{
public:
    char pad[8];
    ASStringManager* pManager;  // 0x08
    char pad2[0x8];
    unsigned int RefCount;      // 0x18
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum { kKindMask = 0x1f, kString = 10, kStringEmpty = 12 };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    void AssignUnsafe(const ASString& v);

    unsigned long Flags;
    void* Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142081480
void Value::AssignUnsafe(const ASString& v)
{
    if ((char*)v.pNode == v.pNode->pManager->emptyNode)
    {
        Flags = (Flags & ~kKindMask) | kStringEmpty;
        VU t;
        t.VObj[0] = 0;
        value = t;
    }
    else
    {
        Flags = (Flags & ~kKindMask) | kString;
        VU t;
        t.VObj[0] = v.pNode;
        value = t;
        ++((ASStringNode*)value.VObj[0])->RefCount;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString

// @f4 0x1420814e0
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASStringNode {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Value.h + AS3_Value.cpp (AssignUnsafe).
// Layouts from the PDB: Flags +0x00, Bonus +0x08, value +0x10 (16 bytes). ASStringNode's refcount is at +0x18, its manager at
// +0x08, and the manager's null-string node sits AT manager+0x68 (the game compares the node against that address).

struct ASStringManager;

struct ASStringNode {
    char pad_0x08[0x08];
    ASStringManager* pManager;      // +0x08
    char pad_0x10[0x08];            // +0x10
    unsigned int RefCount;          // +0x18

    bool IsNull() const;
    void AddRef() { ++RefCount; }
};

struct ASStringManager {
    char pad_0x68[0x68];            // the null-string node starts at +0x68
    ASStringNode NullNode;
};

inline bool ASStringNode::IsNull() const { return this == &pManager->NullNode; }

// The value union: assignment from a string node copies a 16-byte temporary (its upper half is not initialised by the
// constructor, which is why the game loads it from its own frame).
union VU {
    ASStringNode* VStr;
    long long raw[2];

    VU() {}
    VU(ASStringNode* p) { VStr = p; }
};

struct Value {
    unsigned int Flags;             // +0x00
    unsigned int pad_0x04;
    void* Bonus;                    // +0x08
    VU value;                       // +0x10

    void SetKind(unsigned int k) { Flags = (Flags & ~0x1Fu) | k; }
    void AssignUnsafe(ASStringNode* v);
};

void Value::AssignUnsafe(ASStringNode* v)
{
    value = v;
    if (v)
    {
        if (v->IsNull())
        {
            value = (ASStringNode*)0;
            SetKind(12);            // kObject
        }
        else
        {
            SetKind(10);            // kString
            v->AddRef();
        }
    }
    else
        SetKind(12);                // kObject
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASStringNode

// @f4 0x142081530
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Class {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct Class
{
    uint8_t unknown000[0x20];
    uint32_t refCount;
};

struct VU
{
    Class* pClass;
    uint64_t data;
};

struct Value
{
    uint32_t Flags;
    uint8_t unknown004[4];
    uint8_t Bonus[8];
    VU value;
};

}
}
}

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Class(Scaleform::GFx::AS3::Value* object, Scaleform::GFx::AS3::Class* v)
{
    Scaleform::GFx::AS3::VU temp;
    temp.pClass = v;
    object->Flags &= 0xffffffed;
    object->Flags |= 0xd;
    object->value = temp;
    if (v != NULL)
    {
        v->refCount = (v->refCount + 1) & 0x8fbfffff;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Class

// @f4 0x142081560
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object {
// src: PC_PDB_2019 0x142081560
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase
{
public:
    // Adds one reference, dropping the collector's mark bits.
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
protected:
    void*    unk00;
    void*    unk08;
    void*    unk10;
    void*    unk18;
    unsigned RefCount;
    unsigned unk24;
};

class Object : public GASRefCountBase
{
public:
    void*    pTraits;
    void*    DynAttrs;
    void*    pUserDataHolder;
};

class Value
{
public:
    struct Extra
    {
        void* unk00;
    };

    struct VU
    {
        explicit VU(Object* p) : VPtr(p) {}
        void*   VPtr;
        void*   unk08;
    };

    void AssignUnsafe(Object* v);

    unsigned Flags;
    Extra    Bonus;
    VU       value;
};

// Stores an object instance into this value without any bookkeeping.
void Value::AssignUnsafe(Object* v)
{
    Flags = (Flags & 0xFFFFFFEC) | 0x0C;
    value = VU(v);
    if (v)
        v->AddRef();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object

// @f4 0x1420bd220
namespace ns_Scaleform_GFx_LoadQueueEntry_PConstruct {
extern void Scaleform_String_operator_assign_Scaleform_String(uint64_t, uint64_t);

void Scaleform_GFx_LoadQueueEntry_PConstruct(int64_t argument1,uint32_t argument2,uint64_t argument3,uint32_t argument4, uint8_t argument5)
{
  *(uint32_t *)(argument1 + 0x10) = argument2;
  *(uint32_t *)(argument1 + 0x14) = argument4;
  *(uint64_t *)(argument1 + 8) = 0;
  Scaleform_String_operator_assign_Scaleform_String((uint64_t)(argument1 + 0x18), (uint64_t)(argument3));
  *(uint32_t *)(argument1 + 0x20) = 0xffffffff;
  *(uint8_t *)(argument1 + 0x24) = argument5;
  *(uint8_t *)(argument1 + 0x25) = 0;
  return;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntry_PConstruct

// @f4 0x1420bd260
namespace ns_Scaleform_File_PRead32 {
// src: PC_PDB_2019 0x1420bd260

namespace Scaleform
{
    // The file interface: the read entry sits at vtable slot 10.
    class File
    {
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
        virtual void Read(void* pData, unsigned int numBytes);
        virtual void Slot11();

    private:
        unsigned long PRead32();
    };

    // src: PC_PDB_2019 0x1420bd260
    unsigned long File::PRead32()
    {
        unsigned long value = 0;
        Read(&value, sizeof(value));
        return value;
    }
}
}   // namespace ns_Scaleform_File_PRead32

// @f4 0x1420bd290
namespace ns_Scaleform_File_PRead8 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class File
{
public:
    virtual void unknown000();
    virtual const char* unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual int unknown020();
    virtual int64_t unknown028();
    virtual int unknown030();
    virtual int64_t unknown038();
    virtual int unknown040();
    virtual int unknown048();
    virtual int unknown050(unsigned char* buffer, int count);
};

}

unsigned char Scaleform_File_PRead8(Scaleform::File* const object)
{
    unsigned char v;
    v = 0;
    object->unknown050(&v, 1);
    return v;
}
}   // namespace ns_Scaleform_File_PRead8

// @f4 0x1420bd2c0
namespace ns_Scaleform_File_PWrite32 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_File_PWrite32(int64_t *argument1,uint32_t argument2)
{

  ((Callback3V)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(&argument2), (uint64_t)(4));
  return;
}
}   // namespace ns_Scaleform_File_PWrite32

// @f4 0x1420bdbc0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Pick {
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					class Array;
				}
			}

			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				unsigned int uiRefCount;

				void Release()
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Array : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				// src: PC_PDB_2019 0x1420bdbc0
				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Instances::fl::Array>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Pick

// @f4 0x1420bdc20
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_Pick {
// src: PC_PDB_2019 0x1420bdc20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class Class : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Class>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_Pick

// @f4 0x1420bdc80
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Pick {
// src: PC_PDB_2019 0x1420bdc80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class GASRefCountBase : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::GASRefCountBase>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Pick

// @f4 0x1420bdce0
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class GlobalObjectScript
{
public:
    uint8_t pad0[0x20];
    uint32_t RefCount;
};
}
}

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InstanceTraits::fl::GlobalObjectScript* target);

template <class T>
class SPtr
{
public:
    SPtr& Pick(T* p);
    T* pObject;
};

// src: PC_PDB_2019 0x1420bdce0
template <>
SPtr<InstanceTraits::fl::GlobalObjectScript>& SPtr<InstanceTraits::fl::GlobalObjectScript>::Pick(InstanceTraits::fl::GlobalObjectScript* p)
{
    InstanceTraits::fl::GlobalObjectScript* current = pObject;

    if (p != current)
    {
        if (current != 0)
        {
            if ((((uintptr_t)current) & 1) != 0)
            {
                pObject = (InstanceTraits::fl::GlobalObjectScript*)((uintptr_t)current - 1);
            }
            else
            {
                uint32_t flags = current->RefCount;
                if ((flags & 0x3fffff) != 0)
                {
                    current->RefCount = flags - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
        pObject = p;
    }
    return *this;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript

// @f4 0x1420bdd40
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_Pick {
// src: PC_PDB_2019 0x1420bdd40
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class NamespaceSet : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::NamespaceSet>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_Pick

// @f4 0x1420bdda0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_Pick {
// src: PC_PDB_2019 0x1420bdda0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class Object : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Object>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_Pick

// @f4 0x1420bde00
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Pick {
// src: PC_PDB_2019 0x1420bde00
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class Traits : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Pick

// @f4 0x1420bde60
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Pick {
// src: PC_PDB_2019 0x1420bde60
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XML : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XML>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Pick

// @f4 0x1420bdec0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_Pick {
// src: PC_PDB_2019 0x1420bdec0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class XMLSupport : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::XMLSupport>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_Pick

// @f4 0x1420bdf30
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Value {
namespace Scaleform {
class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void Free(void* p); };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform { namespace GFx { namespace AS3 {
class WeakProxy { public: void Release() { if (--RefCount == 0) Scaleform_Memory_pGlobalHeap->Free(this); } int RefCount; };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Pick(Value& other);
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                pWeakProxy->Release();
                Flags &= ~(kKindMask | kWeakRef);
                pWeakProxy = 0;
                v1 = 0;
                v2 = 0;
            } else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
private:
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;          // 00
    WeakProxy* pWeakProxy;   // 08 (Bonus)
    void* v1;                // 10
    void* v2;                // 18
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420bdf30
void Value::Pick(Value& other) {
    Release();
    _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Value

// @f4 0x1420bdfc0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_VSBase {
struct Handle {
    uint32_t flags;
    uint32_t unk04;
    uint32_t* refCount;
    uint64_t unk10;
    uint64_t unk18;
};

struct Notifier {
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
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(uint32_t* count) = 0;
};

extern Notifier* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Value_ReleaseInternal(Handle* handle);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_VSBase(Handle* self, Handle** source)
{
    uint32_t flags = self->flags;
    int type = flags & 0x1f;
    if (type > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            uint32_t* count = self->refCount;
            if (--(*count) == 0)
                Scaleform_Memory_pGlobalHeap->unk60(count);
            self->refCount = 0;
            self->unk10 = 0;
            self->unk18 = 0;
            self->flags &= 0xfffffde0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(self);
        }
    }
    Handle* next = *source;
    self->flags = next->flags;
    self->refCount = next->refCount;
    self->unk10 = next->unk10;
    self->unk18 = next->unk18;
    --(*source);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_VSBase

// @f4 0x1420d1000
namespace ns_Scaleform_GFx_DisplayObjectBase_SetParent {
struct Obj
{
    char pad[56];
    __int64 f;
    void Scaleform_GFx_DisplayObjectBase_SetParent(__int64 v);
};

void Obj::Scaleform_GFx_DisplayObjectBase_SetParent(__int64 v)
{
    f = v;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetParent

// @f4 0x1420d1010
namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_SetParentTraits {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(void*);

void Scaleform_GFx_AS3_ClassTraits_ClassClass_SetParentTraits(Object* apArg1)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(&apArg1->m90);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_SetParentTraits

// @f4 0x1420d1020
namespace ns_Scaleform_GFx_AS3_Traits_SetParentTraits {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(void*);

void Scaleform_GFx_AS3_Traits_SetParentTraits(Object* apArg1)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(&apArg1->m90);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetParentTraits

// @f4 0x1420d1030
namespace ns_Scaleform_GFx_InteractiveObject_SetPause {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_SetPause() {
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_SetPause

// @f4 0x1420d1040
namespace ns_Scaleform_GFx_InteractiveObject_SetPlayState {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_SetPlayState() {
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_SetPlayState

// @f4 0x1420d1050
namespace ns_Scaleform_Render_Point_float_SetPoint_Scaleform_Render_Point_float {
struct Object
{
    uint32_t id;
    float value;
};

void Scaleform_Render_Point_float_SetPoint_Scaleform_Render_Point_float(Object* dest, const Object* src)
{
    uint32_t id = src->id;
    __m128 value = _mm_load_ss(&src->value);
    *&dest->id = id;
    _mm_store_ss(&dest->value, value);
}
}   // namespace ns_Scaleform_Render_Point_float_SetPoint_Scaleform_Render_Point_float

// @f4 0x1420d1060
namespace ns_Scaleform_Render_Point_float_SetPoint_float {
// Stores the value into both floats of the pair held by the object.
void Scaleform_Render_Point_float_SetPoint_float(float* values, float v)
{
    values[0] = values[1] = v;
}
}   // namespace ns_Scaleform_Render_Point_float_SetPoint_float

// @f4 0x1420d1070
namespace ns_Scaleform_Render_Point_float_SetPoint_float_float {
struct Vec2
{
    float x;
    float y;
};

void Scaleform_Render_Point_float_SetPoint_float_float(Vec2* out, float x, float y)
{
    out->x = x;
    out->y = y;
}
}   // namespace ns_Scaleform_Render_Point_float_SetPoint_float_float

// @f4 0x1420d1080
namespace ns_Scaleform_GFx_Value_DisplayInfo_SetProjectionMatrix3D {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x90];
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    int mb8; // +0xb8
    int mbc; // +0xbc
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    uint8_t padd0[0x4];
    unsigned short md4; // +0xd4
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};


void Scaleform_GFx_Value_DisplayInfo_SetProjectionMatrix3D(Object* apArg1, Object2* apArg2)
{
    if (apArg2 != 0)
    {
        apArg1->md4 |= 0x1000;
        apArg1->m90 = apArg2->m0;
        apArg1->m94 = apArg2->m4;
        apArg1->m98 = apArg2->m8;
        apArg1->m9c = apArg2->mc;
        apArg1->ma0 = apArg2->m10;
        apArg1->ma4 = apArg2->m14;
        apArg1->ma8 = apArg2->m18;
        apArg1->mac = apArg2->m1c;
        apArg1->mb0 = apArg2->m20;
        apArg1->mb4 = apArg2->m24;
        apArg1->mb8 = apArg2->m28;
        apArg1->mbc = apArg2->m2c;
        apArg1->mc0 = apArg2->m30;
        apArg1->mc4 = apArg2->m34;
        apArg1->mc8 = apArg2->m38;
        apArg1->mcc = apArg2->m3c;
        return;
    }
    apArg1->md4 &= 0xefff;
}
}   // namespace ns_Scaleform_GFx_Value_DisplayInfo_SetProjectionMatrix3D

// @f4 0x1420d14f0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All

// @f4 0x1420d1570
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr

// @f4 0x1420d15f0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_SetPtr

// @f4 0x1420d1670
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_SetPtr {
struct RefCounted_1420d0f30;

struct RefCounted_1420d1670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1420d0f30*);

RefCounted_1420d1670** Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_SetPtr(RefCounted_1420d1670** slot, RefCounted_1420d1670* incoming)
{
    if (incoming != *slot)
    {
        if (incoming != 0)
            ++incoming->refCount;

        RefCounted_1420d1670* previous = *slot;
        if (previous != 0)
        {
            if (((uintptr_t)previous & 1) != 0)
            {
                *slot = (RefCounted_1420d1670*)((uintptr_t)previous - 1);
            }
            else if (--previous->refCount == 0)
            {
                Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1420d0f30*)previous);
            }
        }
        *slot = incoming;
    }
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_SetPtr

// @f4 0x1420d16d0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr

// @f4 0x1420d1750
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_BitmapData {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_BitmapData(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_BitmapData

// @f4 0x1420d17d0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr

// @f4 0x1420d1850
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_SetPtr {
// src: PC_PDB_2019 0x1420d1850
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
    void* vtbl;
    mutable int RefCount;
};

namespace GFx {

class DisplayObject : public RefCountNTSImpl
{
};

namespace AS3 {

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = p;
        }
        return *this;
    }
    T* pObject;
};

template SPtr<DisplayObject>& SPtr<DisplayObject>::SetPtr(DisplayObject*);

} } }
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_SetPtr

// @f4 0x1420d18b0
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject

// @f4 0x1420d1930
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr

// @f4 0x1420d19b0
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader

// @f4 0x1420d1a30
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2 {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2

// @f4 0x1420d1ab0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_SetPtr

// @f4 0x1420d1b30
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr

// @f4 0x1420d1bb0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_utils_Timer_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_utils_Timer_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_utils_Timer_SetPtr

// @f4 0x1420d1c30
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLLoader {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLLoader(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLLoader

// @f4 0x1420d1cb0
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest

// @f4 0x1420d1d30
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_SetPtr(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_SetPtr

// @f4 0x1420d1eb0
namespace ns_Scaleform_GFx_AS3_Multiname_SetRTNamespace {
extern void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(uint64_t);

void Scaleform_GFx_AS3_Multiname_SetRTNamespace(uint32_t *argument1)
{
  Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr((uint64_t)(argument1 + 2));
  *argument1 = *argument1 & 0xfffffffc;
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_SetRTNamespace

// @f4 0x1420d1ed0
namespace ns_Scaleform_GFx_DisplayObjectBase_SetRatio {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_SetRatio() {
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetRatio

// @f4 0x1420d1ee0
namespace ns_Scaleform_GFx_AS3_ShapeObject_SetRatio {
struct HeapRegion;

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x08];
    uint16_t type;
};

struct Object {
    uint8_t unk00[0x48];
    void* owner;
};

struct Target {
    uint8_t unk00[0x98];
    float value;
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(Object* object);
void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* owner, int size);

void Scaleform_GFx_AS3_ShapeObject_SetRatio(Object* object, float value)
{
    void* block = Scaleform_GFx_DisplayObjectBase_GetRenderNode(object);
    if (block != 0)
    {
        uintptr_t address = (uintptr_t)block;
        HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
        int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
        int64_t index = offset / 56;
        HeapPageLookup* lookup = *(HeapPageLookup**)((uint8_t*)region + 0x20);
        HeapSlotOwner* owner = (HeapSlotOwner*)lookup->slots[(uint32_t)index];
        if (owner->type == 3)
        {
            Target* target = (Target*)Scaleform_Render_ContextImpl_Entry_getWritableData(object->owner, 0x10);
            target->value = value;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_SetRatio

// @f4 0x1420d7b20
namespace ns_Scaleform_GFx_ASString_Substring {
extern uint64_t Scaleform_GFx_ASConstString_SubstringNode(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASString_Substring(uint64_t argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4)
{
  int64_t value1;

  value1 = Scaleform_GFx_ASConstString_SubstringNode((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace ns_Scaleform_GFx_ASString_Substring

// @f4 0x1420d7b50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_SupportsInterface {
// src: PC_PDB_2019 0x1420d7b50
// Scaleform::GFx::AS3::InstanceTraits::CTraits::SupportsInterface

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname {
public:
    bool IsAnyType() const;
    char reserved[0x30];
};

namespace ClassTraits {
class Traits;
}

class VMAppDomain {
public:
    ClassTraits::Traits** GetClassTrait(const Multiname& name);
};

template <class T, int N>
class MultinameHash {
public:
    T* Get(const Multiname& name);
};

namespace InstanceTraits {

class Traits {
public:
    virtual bool v00() const;
    virtual bool v01() const;
    virtual bool v02() const;
    virtual bool v03() const;
    virtual bool v04() const;
    virtual bool v05() const;
    virtual bool v06() const;
    virtual bool v07() const;
    virtual bool v08() const;
    virtual bool v09() const;
    virtual bool v10() const;
    virtual bool v11() const;
    virtual bool v12() const;
    virtual bool compare(const Traits& other) const;
};

} // namespace InstanceTraits

namespace ClassTraits {

class Traits {
public:
    char reserved[0xc8];
    InstanceTraits::Traits* instanceTraits;
};

} // namespace ClassTraits

struct DomainData {
    char reserved[0x28];
    VMAppDomain* domain;
    MultinameHash<ClassTraits::Traits*, 329> hash;
};

struct DomainHolder {
    char reserved[0x30];
    DomainData* data;
};

struct VM {
    char reserved0[0x198];
    DomainData* defaultData;
    char reserved1[0x30];
    ClassTraits::Traits* anyTypeTrait;
};

namespace InstanceTraits {

class CTraits {
public:
    virtual bool c00() const;
    virtual bool c01() const;
    virtual bool c02() const;
    virtual bool c03() const;
    virtual bool c04() const;
    virtual bool c05() const;
    virtual bool c06() const;
    virtual DomainHolder* domainHolder() const = 0;

    virtual bool SupportsInterface(const Traits& itraits) const;

    char reserved0[0x78];
    VM* vm;
    char reserved1[0x50];
    Multiname* implementsInterfaces;
    uint64_t implementsInterfacesCount;
};

bool CTraits::SupportsInterface(const Traits& itraits) const
{
    VM* vm = this->vm;
    for (uint64_t i = 0; i < this->implementsInterfacesCount; ++i) {
        DomainHolder* holder = this->domainHolder();
        DomainData* data;
        if (holder)
            data = holder->data;
        else
            data = this->vm->defaultData;

        const Multiname& name = this->implementsInterfaces[i];
        ClassTraits::Traits* trait = 0;
        if (name.IsAnyType()) {
            trait = vm->anyTypeTrait;
        } else {
            ClassTraits::Traits** found = 0;
            if (data->domain)
                found = data->domain->GetClassTrait(name);
            if (!found)
                found = data->hash.Get(name);
            if (found)
                trait = *found;
        }
        if (!trait)
            continue;
        InstanceTraits::Traits* instanceTraits = trait->instanceTraits;
        if (instanceTraits == &itraits || instanceTraits->compare(itraits))
            return true;
    }
    return false;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_SupportsInterface

// @f4 0x1420d7c60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_SupportsInterface {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_InstanceTraits_Traits_SupportsInterface()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_SupportsInterface

// @f4 0x1420d7c70
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_SuspendGC {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class ASRefCountCollector
{
public:
    uint8_t unknown000[0xe4];
    uint8_t SuspendCnt;

    void SuspendGC(bool suspend);
};

}
}
}

void Scaleform::GFx::AS3::ASRefCountCollector::SuspendGC(bool suspend)
{
    if (suspend)
        ++SuspendCnt;
    else
        --SuspendCnt;
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_SuspendGC

// @f4 0x1420d7c90
namespace ns_Scaleform_GFx_AS3_MovieRoot_SuspendGC {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct GCState
{
    uint8_t unknown000[0xe4];
    uint8_t suspendCount;
};

struct MemContextHolder
{
    uint8_t unknown000[0x20];
    GCState* gcState;
};

class MovieRoot
{
public:
    uint8_t unknown000[0x40];
    MemContextHolder* MemContext;
    uint8_t unknown048[0x460];
};

void Scaleform_GFx_AS3_MovieRoot_SuspendGC(MovieRoot* const object, bool suspend)
{
    GCState* state = object->MemContext->gcState;
    if (suspend)
        ++state->suspendCount;
    else
        --state->suspendCount;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_SuspendGC

// @f4 0x1420d7cb0
namespace ns_Scaleform_GFx_AS3_Value_Swap {
// src: Scaleform/GFx/AS3/AS3_All.cpp
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                union Extra
                {
                    uint64_t uiValue;
                    void* pvValue;
                };

                union VU
                {
                    uint64_t auValue[2];
                    void* apvValue[2];
                };

                Value()
                {
                }

                Value(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;
                }

                Value& operator=(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;
                    return *this;
                }

                void Swap(Value& other);

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420d7cb0
void Scaleform::GFx::AS3::Value::Swap(Value& other)
{
    Value t = other;
    other = *this;
    *this = t;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Swap

// @f4 0x1420d7d00
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildren {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjectBase;

		class DisplayList
		{
		public:
			intptr_t FindDisplayIndex(const DisplayObjectBase* pchar) const;
		};

		struct DisplayObjContainer
		{
			uint8_t unk00[0xD8];
			DisplayList mDisplayList;  // D8
		};

		namespace AS3
		{
			class AvmDisplayObjContainer
			{
			public:
				bool SwapChildren(DisplayObjectBase* ch1, DisplayObjectBase* ch2);
				bool SwapChildrenAt(unsigned i1, unsigned i2);

				uint8_t unk00[0x18];
				DisplayObjContainer* pDispObj;  // 18
			};

			// src: PC_PDB_2019 0x1420d7d00
			bool AvmDisplayObjContainer::SwapChildren(DisplayObjectBase* ch1, DisplayObjectBase* ch2)
			{
				DisplayList& dl = pDispObj->mDisplayList;
				const intptr_t i1 = dl.FindDisplayIndex(ch1);
				const intptr_t i2 = dl.FindDisplayIndex(ch2);
				return SwapChildrenAt(static_cast<unsigned>(i1), static_cast<unsigned>(i2));
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildren

// @f4 0x1420d7d60
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildrenAt {
// src: PC_PDB_2019 0x1420d7d60 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (members, FlagMasks value, slots, SetDepth, SetCreateFrame, IsInteractiveObject,
        // CharToInteractiveObject_Unsafe, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void SetAcceptAnimMoves(bool accept);

            void SetDepth(int depth) { Depth = depth; }
            void SetCreateFrame(unsigned int frame) { CreateFrame = frame; }
            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            InteractiveObject* CharToInteractiveObject_Unsafe();

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            uint8_t unknown008[0x24];
            int Depth;
            unsigned int CreateFrame;
            uint8_t unknown034[0x36];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // the caller has checked that this is an interactive object
        inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
        {
            return static_cast<InteractiveObject*>(this);
        }

        // src: PDB 1.10.155 (members, DisplayEntry, GetCount, GetDisplayObject, SwapEntriesAtIndexes, InvalidateDepthMappings)
        class DisplayList
        {
        public:
            struct DisplayEntry
            {
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                uint8_t unknown008[0x8];
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }
            bool SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 first, unsigned __int64 second);

            // 1 | 2: the depth map is out of date and the list may hold foreign entries
            void InvalidateDepthMappings() { Flags |= 0x3; }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            uint8_t unknown018[0x12];
            unsigned char Flags;
        };

        // src: PDB 1.10.155 (base, member, GetDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            DisplayList mDisplayList;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, members, GetDispObj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                DisplayObject* GetDispObj() const { return pDispObj; }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases, layout, MoveBranchInPlayList)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                void MoveBranchInPlayList();

                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj); forced inline, as the library declares it
            __forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(object->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            // src: PDB 1.10.155 (bases, GetDisplayObjContainer, GetDisplayList, SwapChildrenAt)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
                DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }

                bool SwapChildrenAt(unsigned int i1, unsigned int i2);
            };

            bool AvmDisplayObjContainer::SwapChildrenAt(unsigned int i1, unsigned int i2)
            {
                DisplayList& list = GetDisplayList();
                if (i1 >= list.GetCount())
                {
                    return false;
                }
                if (i2 >= list.GetCount())
                {
                    return false;
                }
                if (!list.SwapEntriesAtIndexes(GetDisplayObjContainer(), i1, i2))
                {
                    return false;
                }

                // a swapped child leaves the timeline's control: no frame, no depth
                DisplayObjectBase* first = list.GetDisplayObject(i1);
                DisplayObjectBase* second = list.GetDisplayObject(i2);
                if (first)
                {
                    first->SetAcceptAnimMoves(false);
                    first->SetCreateFrame(0);
                    first->SetDepth(-1);
                }
                if (second)
                {
                    second->SetAcceptAnimMoves(false);
                    second->SetCreateFrame(0);
                    second->SetDepth(-1);
                }
                list.InvalidateDepthMappings();

                if (first->IsInteractiveObject())
                {
                    ToAvmInteractiveObj(first->CharToInteractiveObject_Unsafe())->MoveBranchInPlayList();
                }
                if (second->IsInteractiveObject())
                {
                    ToAvmInteractiveObj(second->CharToInteractiveObject_Unsafe())->MoveBranchInPlayList();
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildrenAt

// @f4 0x1420d7fa0
namespace ns_Scaleform_GFx_AS3_VSBase_SwapTop {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned int Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct Payload {
        uintptr_t first, second;
    } value;
public:
    enum PickType { PickValue };
    Value(Value& other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.Flags = 0;
    }

    void PickUnsafe(Value& other);
};

template<class T>
inline void PrefetchObj(const T* object) {
    for (size_t offset = 0; offset < sizeof(T); offset += 32)
        _mm_prefetch(reinterpret_cast<const char*>(object) + offset, _MM_HINT_T1);
}

inline void Value::PickUnsafe(Value& other) {
    PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}

class VSBase {
    Value* pCurrent;
    Value* pStack;
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return pCurrent[-1]; }
public:
    void SwapTop();
};

// src: PC_PDB_2019 0x1420d7fa0
void VSBase::SwapTop() {
    Value saved(Top0(), Value::PickValue);
    Top0().PickUnsafe(Top1());
    Top1().PickUnsafe(saved);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VSBase_SwapTop

// @f4 0x1420ed060
namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal3 {
struct Object;
struct Type1_68;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	char pad48[0x20];
	Type1_68* p68;
};

struct Member60_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x60];
	Member60_Type1_68 k60;
};

unsigned __int64 Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Value(void*, unsigned __int64);

void Scaleform_GFx_AS3_VM_exec_setlocal3(Object* apThis)
{
	unsigned __int64 r0 = Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Value(&apThis->p68->k60, apThis->u40);
	unsigned __int64 v0 = r0;
	apThis->u40 = apThis->u40 + 0xffffffffffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal3

// @f4 0x1420ed090
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal {
// src: PC_PDB_2019 0x1420ed090 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, enumerators)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    template <int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heap, unsigned __int64 target);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        // grow or shrink; new slots are default-built in place
        void Resize(unsigned __int64 wanted)
        {
            unsigned __int64 before = this->Size;
            this->ResizeNoConstruct(pHeap, wanted);
            if (wanted > before)
            {
                T* slot = this->Data + before;
                for (unsigned __int64 n = wanted - before; n != 0; --n, ++slot)
                {
                    new (slot) T();
                }
            }
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PopBack, Back, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }
        T& Back() { return Data.Data[Data.Size - 1]; }
        T& operator[](unsigned __int64 i) { return Data.Data[i]; }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (class, member pData, Set)
    template <class Allocation>
    class FixedBitSetBase
    {
    public:
        // set one bit: the byte holding it gets its bit or-ed in
        void Set(unsigned bitIndex)
        {
            pData[bitIndex >> 3] |= static_cast<unsigned char>(1 << (bitIndex & 7));
        }

        unsigned char* pData;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type, enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_setlocal = 0x63
                    };
                };
            }

            class WeakProxy;

            // src: PDB 1.10.155 (members, Assign, assignment)
            class Value
            {
            public:
                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(0) {}

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

                unsigned long Flags;
                Extra Bonus;
                unsigned char unknown010[0x10];
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members up to CF, PushNewOpCode)
            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode code, unsigned __int64 offset);

                unsigned char unknown000[0x28];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to RegistersAlive, exec_setlocal)
                class State
                {
                public:
                    void exec_setlocal(unsigned long rnum);

                    Tracer& GetTracer() const { return *pTracer; }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }
                    Value& BackOpValue() { return OpStack.Back(); }

                    void SetRegister(AbsoluteIndex index, const Value& v)
                    {
                        Registers[index.Get()] = v;
                        RegistersAlive.Set(index.Get());
                    }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x20];
                    FixedBitSetBase<AllocatorLH<341> > RegistersAlive;
                    unsigned char unknown080[0x8];
                };

                // src: PC_PDB_2019 0x1420ed090 (function name)
                // written after the Scaleform GFx 4.3 source
                void State::exec_setlocal(unsigned long rnum)
                {
                    // the top of the stack goes into the register, which is then marked as holding a value
                    GetTracer().PushNewOpCode(Abc::Code::op_setlocal, rnum);

                    Value& value = BackOpValue();

                    SetRegister(AbsoluteIndex(rnum), value);

                    PopOp();
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal

// @f4 0x1420ed160
namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal {
uint64_t Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Value(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_VM_exec_setlocal(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    const uint64_t callResult1 = Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Value(((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 5) + value2), value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x40) + 0xffffffffffffffe0ULL);
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal

// @f4 0x1420ed7c0
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf32 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sf32(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf32

// @f4 0x1420ed820
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf64 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sf64(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf64

// @f4 0x1420ed880
namespace ns_Scaleform_GFx_AS3_TR_State_exec_si16 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_si16(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_si16

// @f4 0x1420ed8e0
namespace ns_Scaleform_GFx_AS3_TR_State_exec_si32 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_si32(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_si32

// @f4 0x1420ed940
namespace ns_Scaleform_GFx_AS3_TR_State_exec_si8 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_si8(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_si8

// @f4 0x1420ed9a0
namespace ns_Scaleform_GFx_AS3_VM_exec_strictequals {
namespace Scaleform {
class MemoryHeap {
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct WeakProxy {
    uint32_t RefCount;
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    WeakProxy* Bonus;
    uint64_t V1;
    uint64_t V2;

    void SetBool(bool v);

private:
    friend class VM;
    void ReleaseInternal();
};

bool StrictEqual(const Value& l, const Value& r);

struct ValueStack {
    Value* pCurrent;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    void PopBack() {
        pCurrent -= 1;
    }
};

struct OpStackFrame {
    Value v;
    Value* pTop;
    ~OpStackFrame() {}
};

class VM {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ValueStack OpStack;

    void exec_strictequals();
};

// src: PC_PDB_2019 0x1420ed9a0
void VM::exec_strictequals() {
    Value* top = OpStack.pCurrent;
    WeakProxy* object = top->Bonus;
    uint32_t type = top->Flags;

    {
        OpStackFrame stack;
        uint64_t v1 = top->V1;
        stack.v.Flags = type;
        stack.v.V1 = v1;
        stack.v.V2 = top->V2;
        stack.v.Bonus = object;
        OpStack.PopBack();
        Value* frame = OpStack.pCurrent;
        stack.pTop = frame;

        frame->SetBool(StrictEqual(*frame, stack.v));

        if ((int32_t)(type & 0x1f) > 9) {
            if ((uint8_t)(type >> 9) & 1) {
                if (--object->RefCount != 0)
                    return;
            } else {
                stack.v.ReleaseInternal();
                return;
            }
        } else {
            return;
        }
    }

    Scaleform_Memory_pGlobalHeap->Free(object);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_strictequals

// @f4 0x1420eda50
namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract {
struct E_1420eda50 { char pad[0xc8]; void* value; };
struct D_1420eda50 { char pad[0x1f8]; E_1420eda50* e; };
struct C_1420eda50 { char pad[0x28]; D_1420eda50* d; };
struct B_1420eda50 { char pad[0x28]; C_1420eda50* c; };
struct A_1420eda50 { char pad[0x20]; B_1420eda50* b; };
struct Ctx { A_1420eda50* a; };

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(Ctx* ctx, int id, void* value, int n);

void Scaleform_GFx_AS3_TR_State_exec_subtract(Ctx* ctx)
{
    int n = 0x7d;
    Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(ctx, n + 0x24, ctx->a->b->c->d->e->value, n);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract

// @f4 0x1420edc40
namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract_i {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(Object*, unsigned int, unsigned __int64, unsigned int);

void Scaleform_GFx_AS3_TR_State_exec_subtract_i(Object* apThis)
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(apThis, 0xc6, apThis->p0->p20->p28->p28->p200->uc8, 0x7a);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract_i

// @f4 0x1420edc70
namespace ns_Scaleform_GFx_AS3_VM_exec_subtract_i {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" long Scaleform_GFx_AS3_ToType_long_tmp;

namespace Scaleform {

struct MemoryHeap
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
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    __declspec(noalias) void SetSInt32(long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_subtract_i();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertRightOperand(Value& right)
{
    long converted;
    if (right.Convert2Int32(converted))
    {
        right.SetSInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2Int32(converted))
        return ConversionFailed;
    left.SetSInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    long& Reference;
    const bool Passed;
    OperandView(long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    long& Get() const { return Reference; }
};

inline OperandView SelectOperand(long& normal, long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420edc70
void VM::exec_subtract_i()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertRightOperand(right);
    const long subtrahend =
        SelectOperand(right.value.VInt, Scaleform_GFx_AS3_ToType_long_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long* operand = &Scaleform_GFx_AS3_ToType_long_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand -= subtrahend;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_subtract_i

// @f4 0x1420eddc0
namespace ns_Scaleform_GFx_AS3_TR_State_exec_swap {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_Scaleform_GFx_AS3_Abc_Code_OpCode(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_TR_State_SwapOp(Object*);

void Scaleform_GFx_AS3_TR_State_exec_swap(Object* apThis, unsigned char auiArg1)
{
	if (!(unsigned char)auiArg1)
	{
	Scaleform_GFx_AS3_Tracer_PushNewOpCode_Scaleform_GFx_AS3_Abc_Code_OpCode(apThis->u0, 0x2b);
	}
	Scaleform_GFx_AS3_TR_State_SwapOp(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_swap

// @f4 0x1420eddf0
namespace ns_Scaleform_GFx_AS3_VM_exec_swap {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned int Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct Payload {
        uintptr_t first, second;
    } value;
public:
    enum PickType { PickValue };
    Value(Value& other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.Flags = 0;
    }

    void PickUnsafe(Value& other);
};

template<class T>
inline void PrefetchObj(const T* object) {
    for (size_t offset = 0; offset < sizeof(T); offset += 32)
        _mm_prefetch(reinterpret_cast<const char*>(object) + offset, _MM_HINT_T1);
}

inline void Value::PickUnsafe(Value& other) {
    PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}

class VSBase {
    Value* pCurrent;
    Value* pStack;
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return pCurrent[-1]; }
public:
    void SwapTop();
};

inline void VSBase::SwapTop() {
    Value saved(Top0(), Value::PickValue);
    Top0().PickUnsafe(Top1());
    Top1().PickUnsafe(saved);
}

class ValueStack : public VSBase {
    void* pCurrentPage;
    void* pReservedPage;
};

class VM {
public:
    virtual ~VM();
    void exec_swap();
private:
    bool Initialized, InDestructor, LoadingAbcFile;
    void* StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420eddf0
void VM::exec_swap() {
    OpStack.SwapTop();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_swap

// @f4 0x1420ede60
namespace ns_Scaleform_GFx_AS3_TR_State_exec_switch {
// src: reasoned names from the record initialization and offset calculations
struct FixupRecord {
    FixupRecord() : kind(0), target(0) {}

    uint32_t kind;
    void* target;
    uint64_t offset;
    uint64_t length;
};

struct FixupRecords {
    void PopBack(void* allocator);

    FixupRecord* data;
    size_t size;
    size_t capacity;
};

struct OffsetLookup;
struct FixupTarget;
struct FixupTable;

struct FixupWriter {
    uint64_t position;
    uint64_t start;
    uint64_t limit;
    void* output;
    void* allocator;
    void* labels;
    uint64_t baseOffset;
    uint64_t endOffset;
    void* relocations;
    OffsetLookup* offsets;
};

struct FixupTable {
    FixupWriter* writer;
    void* parent;
    uint64_t startOffset;
    uint64_t endOffset;
    void* labels;
    void* targets;
    void* allocator;
    FixupRecords records;
    void* recordAllocator;
};

struct FixupTarget {
    uint64_t offset;
};

void Scaleform_GFx_AS3_Tracer_AddBlock(FixupWriter* writer, FixupTable* table, uint64_t offset, int kind, bool relative);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_Scaleform_GFx_AS3_Abc_Code_OpCode(FixupWriter* writer, int kind);
void Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(FixupWriter* writer, int64_t index);
void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(FixupRecords* records, void* allocator, size_t size);
void Scaleform_GFx_AS3_Tracer_StoreOffset(FixupWriter* writer, uint64_t offset, FixupTable* table, uint32_t displacement,
                   int slot);
uint32_t Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_u_char_u_int64(OffsetLookup* offsets, FixupTarget* target);
int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_u_char_u_int64(OffsetLookup* offsets, FixupTarget* target);

inline void FixupRecords::PopBack(void* allocator) {
    size_t oldSize = size;
    size_t newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(this, allocator, newSize);
    if (newSize > oldSize) {
        FixupRecord* record = data + oldSize;
        size_t count = newSize - oldSize;
        while (count != 0) {
            new (record) FixupRecord;
            ++record;
            --count;
        }
    }
}

// src: reasoned name from the lookup switch opcode and case operands
void EmitLookupSwitch(FixupTable* table, FixupTarget* target) {
    FixupWriter* writer = table->writer;
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_Scaleform_GFx_AS3_Abc_Code_OpCode(writer, 27);

    table->records.PopBack(table->recordAllocator);

    uint64_t baseOffset = writer->baseOffset;
    uint32_t offset = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_u_char_u_int64(writer->offsets, target);
    Scaleform_GFx_AS3_Tracer_StoreOffset(writer, target->offset, table,
                   static_cast<uint32_t>(baseOffset) - static_cast<uint32_t>(target->offset) + offset,
                   1);

    int lastIndex = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_u_char_u_int64(writer->offsets, target);
    Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(writer, lastIndex);
    for (int index = 0; index <= lastIndex; ++index) {
        offset = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_u_char_u_int64(writer->offsets, target);
        Scaleform_GFx_AS3_Tracer_StoreOffset(writer, target->offset, table,
                       static_cast<uint32_t>(baseOffset) - static_cast<uint32_t>(target->offset) +
                           offset,
                       index + 3);
    }
    Scaleform_GFx_AS3_Tracer_AddBlock(writer, table, target->offset, 1, true);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_switch

// @f4 0x1420edf90
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi16 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sxi16(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi16

// @f4 0x1420edff0
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi1 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sxi1(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi1

// Functions of Scaleform/gfx/GFx_MorphCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "shared/Counted.h"
#include "shared/MemoryHeap.h"
#include "types/Scaleform_Render_MeshProvider.h"

// @f4 0x14231faf0  Scaleform/gfx/GFx_ShapeSwf.h:196
namespace ns_Scaleform_GFx_ConstShapeWithStyles_ctor_ShapeDataBase {
struct ConstShapeWithStyles
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 Styles;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* Scaleform_GFx_ConstShapeWithStyles_vftable[];
void Scaleform_GFx_ShapeDataBase_ctor(ConstShapeWithStyles* apThis);

ConstShapeWithStyles* Scaleform_GFx_ConstShapeWithStyles_ctor_ShapeDataBase(ConstShapeWithStyles* apThis)
{
	Scaleform_GFx_ShapeDataBase_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_ConstShapeWithStyles_vftable;
	apThis->Styles = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ConstShapeWithStyles_ctor_ShapeDataBase

// @f4 0x14231fb30  Scaleform/gfx/GFx_MorphCharacter.cpp:31
namespace ns_Scaleform_GFx_MorphCharacterDef_ctor {
extern "C" {
extern char Scaleform_GFx_Resource_vftable;
extern char Scaleform_GFx_MorphCharacterDef_vftable;
}

struct MorphCharacterDef {
    void* vtable;
    uint32_t RefCount;
    uint32_t reserved0c;
    uint64_t pLib;
    uint32_t Id;
    uint32_t reserved1c;
    uint64_t pShapeMeshProvider;
    uint64_t pShape1;
    uint64_t pShape2;
};

extern "C" MorphCharacterDef* Scaleform_GFx_MorphCharacterDef_ctor(volatile MorphCharacterDef* self)
{
    self->vtable = &Scaleform_GFx_Resource_vftable;
    (void)self->RefCount;
    (void)self->RefCount;
    self->RefCount = 1;
    self->pLib = 0;
    self->Id = 0x40000;
    self->pShapeMeshProvider = 0;
    self->vtable = &Scaleform_GFx_MorphCharacterDef_vftable;
    self->pShape1 = 0;
    self->pShape2 = 0;
    return (MorphCharacterDef*)self;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_ctor

// @f4 0x14231fb70
void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

void Scaleform_Array_dtor_Render_FillStyleType(void)
{
    Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();
}

// @f4 0x14231fb80
namespace ns_Scaleform_Array_dtor_Render_StrokeStyleType {
namespace Scaleform
{
    // src: PC_PDB_2019 0x14231fb80
    namespace Render
    {
        struct StrokeStyleType;
    }

    template <class T, int Stat>
    struct AllocatorGH;

    // src: Reasoned from the array's storage size and default growth policy.
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        ~ArrayDataBase();
    };

    // src: PC_PDB_2019 0x14231fb80
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {};

    template <class DataType>
    class ArrayBase
    {
    protected:
        DataType Data;
    };

    template <class T, int Stat, class SizePolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, SizePolicy> >
    {
    public:
        ~Array();
    };

    // src: PC_PDB_2019 0x14231fb80
    template <>
    Array<Render::StrokeStyleType, 2, ArrayDefaultPolicy>::~Array()
    {}
}
}   // namespace ns_Scaleform_Array_dtor_Render_StrokeStyleType

// @f4 0x14231fb90
void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

void Scaleform_ArrayBase_dtor_FillStyleType_AllocatorGH(void)
{
    Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();
}

// @f4 0x14231fba0
namespace ns_Scaleform_ArrayBase_dtor_StrokeStyleType_AllocatorGH {
// src: PC_PDB_2019 0x14231fba0
namespace Scaleform {
namespace Render {
struct StrokeStyleType;
}

template <class T, int Stat>
struct AllocatorGH;

// src: reasoned from the array's pointer, size and capacity
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    ~ArrayDataBase();
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
};

template <class DataType>
class ArrayBase {
public:
    ~ArrayBase();

private:
    DataType Data;
};

typedef ArrayData<Render::StrokeStyleType, AllocatorGH<Render::StrokeStyleType, 2>,
                  ArrayDefaultPolicy> StrokeStyleData;

// src: PC_PDB_2019 0x14231fba0
template <>
ArrayBase<StrokeStyleData>::~ArrayBase()
{
}
}
}   // namespace ns_Scaleform_ArrayBase_dtor_StrokeStyleType_AllocatorGH

// @f4 0x14231fbb0
void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

void Scaleform_ArrayData_dtor_Render_FillStyleType(void)
{
    Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();
}

// @f4 0x14231fbc0
void Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH();

void Scaleform_ArrayData_dtor_Render_StrokeStyleType(void)
{
    Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH();
}

// @f4 0x14231fbd0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH {
void Scaleform_RefCountImpl_Release(Counted* object);

// A value with a counted object behind it.
struct FillStyleType {
    ~FillStyleType()
    {
        if (pFill) {
            Scaleform_RefCountImpl_Release(pFill);
        }
    }

    uint64_t value;
    Counted* pFill;
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Ends count elements, from the last one down to the first.
inline void DestructArray(FillStyleType* elements, size_t count)
{
    elements += count - 1;
    for (size_t i = 0; i < count; ++i, --elements) {
        elements->~FillStyleType();
    }
}

// The storage of an array: its elements and how many there are.
struct Scaleform_ArrayDataBase {
    void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

    FillStyleType* Data;
    size_t Size;
};

// Ends all elements and gives the storage back.
void Scaleform_ArrayDataBase::Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH()
{
    DestructArray(Data, Size);
    if (Data) {
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH

// @f4 0x14231fc50  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH {
struct Allocator;

struct StrokeStyleType
{
    uint8_t unk00[0x18];
    void* pFill;
    void* pDashes;
};

struct Scaleform_ArrayDataBase
{
    StrokeStyleType* Data;
    uint64_t Size;
};

void Scaleform_RefCountImpl_Release(void* ptr);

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
    virtual void Free(void* data);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH(Scaleform_ArrayDataBase* owner)
{
    uint64_t count = owner->Size;
    StrokeStyleType* entry = owner->Data + count - 1;
    while (count != 0)
    {
        if (entry->pDashes)
            Scaleform_RefCountImpl_Release(entry->pDashes);
        if (entry->pFill)
            Scaleform_RefCountImpl_Release(entry->pFill);
        --entry;
        --count;
    }
    if (owner->Data)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(owner->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH

// @f4 0x14231fce0  Scaleform/gfx/GFx_MorphCharacter.cpp:36
// src: PC_PDB_2019 0x14231fce0 (declaration types; members are read and written at byte offsets)

namespace Scaleform
{
namespace GFx
{
struct MorphCharacterDef
{
    char pad0[0x28];
    uint64_t pShape1; // +0x28
    uint64_t pShape2; // +0x30
};
}
}

extern uint8_t Scaleform_GFx_Resource_vftable[];
extern uint8_t Scaleform_GFx_ShapeBaseCharacterDef_vftable[];
extern uint8_t Scaleform_GFx_MorphCharacterDef_vftable[];
void Scaleform_RefCountImpl_Release(uint8_t*);

void Scaleform_GFx_MorphCharacterDef_dtor(uint8_t* self)
{
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_MorphCharacterDef_vftable;
    if (reinterpret_cast<Scaleform::GFx::MorphCharacterDef*>(self)->pShape2 != (uint64_t)0) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(self + 0x30));
    }
    if (reinterpret_cast<Scaleform::GFx::MorphCharacterDef*>(self)->pShape1 != (uint64_t)0) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(self + 0x28));
    }
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_ShapeBaseCharacterDef_vftable;
    if (((uint64_t*)(self + 0x20))[0] != (uint64_t)0) {
        ((Scaleform::Render::MeshProvider *)(*(uint64_t*)(self + 0x20) + (uint64_t)0x10))->Release();
    }
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_Resource_vftable;
}

// @f4 0x14231fd40  Scaleform/kernel/SF_RefCount.h:462
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_Scaleform_GFx_ConstShapeWithStyles_operator_assign(uint64_t self, uint64_t src)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (value1 != 0) {
        Scaleform_RefCountImpl_Release(value1);
        *reinterpret_cast<uint64_t*>(self) = src;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self) = src;
    return self;
}

// @f4 0x14231fd90
namespace ns_Scaleform_GFx_MorphCharacterDef_scalar_deleting_dtor {
struct ConstShapeWithStyles;
struct ShapeBaseCharacterDef;
struct GFxObjectInterface;
struct MemoryHeap;

struct ConstShapeWithStyles
{
    void* vfptr;
};

struct ShapeBaseCharacterDef
{
    void* vfptr;
    uint8_t pad08[0x18];
    GFxObjectInterface* pObject;
};

struct Scaleform_GFx_MorphCharacterDef
{
    ShapeBaseCharacterDef base;
    ConstShapeWithStyles* __restrict pShape1;
    ConstShapeWithStyles* pShape2;
};

struct GFxObjectInterface
{
    void* vfptr;
};

struct MemoryHeap
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf11();
    virtual void vf10();
    virtual void Free(void*);
};

extern void* Scaleform_GFx_MorphCharacterDef_vftable;
extern void* __restrict Scaleform_GFx_ShapeBaseCharacterDef_vftable;
extern void* Scaleform_GFx_Resource_vftable;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(ConstShapeWithStyles*);

// src: PC_PDB_2019 0x14231fd90
void* Scaleform_GFx_MorphCharacterDef_ScalarDeletingDestructor(Scaleform_GFx_MorphCharacterDef* __restrict self, unsigned int flags)
{
    self->base.vfptr = &Scaleform_GFx_MorphCharacterDef_vftable;
    if (self->pShape2 != nullptr)
        Scaleform_RefCountImpl_Release(self->pShape2);
    if (self->pShape1 != nullptr)
        Scaleform_RefCountImpl_Release(self->pShape1);
    (&self->base.vfptr)[0] = &Scaleform_GFx_ShapeBaseCharacterDef_vftable;
    if (self->base.pObject != nullptr)
    {
        void** vfptr = (void**)self->base.pObject;
        void* __restrict target = (int8_t*)self->base.pObject + 0x10;
        ((Scaleform::Render::MeshProvider *)target)->Release();
    }
    self->base.vfptr = &Scaleform_GFx_Resource_vftable;
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_scalar_deleting_dtor

// @f4 0x14231fee0  Scaleform/gfx/GFx_MorphCharacter.h:53
// Returns zero.
int Scaleform_GFx_MorphCharacterDef_ComputeGeometryHash() { return 0; }

// @f4 0x142320120  Scaleform/gfx/GFx_MorphCharacter.h:46
namespace ns_Scaleform_GFx_MorphCharacterDef_GetRectBoundsLocal {
class MorphCharacterDef;

class MorphCharacterDef
{

public:
	virtual void V0();
	virtual void GetKey();
	virtual void GetResourceTypeCode();
	virtual void GetResourceReport();
	virtual void GetType();
	virtual void Display();
	virtual void DefPointTestLocal();
	virtual void GetBoundsLocal();
};

unsigned __int64 Scaleform_GFx_MorphCharacterDef_GetRectBoundsLocal(MorphCharacterDef* apThis, unsigned __int64 auiArg1)
{
	apThis->GetBoundsLocal();
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_GetRectBoundsLocal

// @f4 0x142320140  Scaleform/gfx/GFx_MorphCharacter.h:55
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* pLib;
    void* unk18;
    void* pShapeMeshProvider;
    void* pShape1;

    void* Scaleform_GFx_MorphCharacterDef_GetShape();
};

// Returns the pointer stored at 0x28.
void* Unknown::Scaleform_GFx_MorphCharacterDef_GetShape()
{
    return pShape1;
}

// @f4 0x142320150  Scaleform/gfx/GFx_MorphCharacter.cpp:423
// Always false (a trivial override).
bool Scaleform_GFx_MorphCharacterDef_IsEqualGeometry()
{
    return false;
}

// @f4 0x142320160  Scaleform/gfx/GFx_MorphCharacter.h:59
namespace ns_Scaleform_GFx_MorphCharacterDef_NeedsResolving {
struct ConstShapeWithStyles
{
    uint8_t unk00[0x18];
    uint8_t Flags; // 0x18
};

// Reasoned: whether either part (0x28, 0x30) has flag 4.
struct MorphCharacterDef
{
    bool Scaleform_GFx_MorphCharacterDef_NeedsResolving() const;

    uint8_t              unk00[0x28];
    ConstShapeWithStyles* pShape1;  // 0x28
    ConstShapeWithStyles* pShape2; // 0x30
};

bool MorphCharacterDef::Scaleform_GFx_MorphCharacterDef_NeedsResolving() const
{
    if ((pShape1->Flags & 4) || (pShape2->Flags & 4))
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_NeedsResolving

// @f4 0x142320180  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorGH {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(void* self, void* a, uint64_t count);
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

struct Scaleform_ArrayBase {
    void* Data_Data;
    uint64_t Data_Size;
};

struct FillStyleType {
    uint32_t Color;
    uint32_t pad04;
    void* pFill;
};

extern "C" void Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorGH(Scaleform_ArrayBase* self, FillStyleType* val)
{
    uint64_t count = self->Data_Size + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(self, self, count);
    uint64_t n = self->Data_Size;
    uint8_t* base = static_cast<uint8_t*>(self->Data_Data) - 0x10;
    FillStyleType* slot = reinterpret_cast<FillStyleType*>(base + (n << 4));
    if (slot != nullptr) {
        slot->Color = val->Color;
        void* p = val->pFill;
        if (p != nullptr) {
            Scaleform_RefCountImpl_AddRef(p);
        }
        slot->pFill = val->pFill;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorGH

// @f4 0x1423201e0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Render_FillStyleType_AllocatorGH {
// A counted object.
struct ComplexFill {
    void Scaleform_RefCountImpl_AddRef() throw();
};

// A counted pointer.
struct Scaleform_Ptr_Scaleform_Render_ComplexFill {
    Scaleform_Ptr_Scaleform_Render_ComplexFill(const Scaleform_Ptr_Scaleform_Render_ComplexFill& other) throw()
    {
        if (other.pObject) {
            other.pObject->Scaleform_RefCountImpl_AddRef();
        }
        pObject = other.pObject;
    }

    ComplexFill* pObject;
};

// A number together with a counted object.
struct FillStyleType {
    FillStyleType(const FillStyleType& other) throw() : Color(other.Color), pFill(other.pFill) {}

    uint32_t Color;
    Scaleform_Ptr_Scaleform_Render_ComplexFill pFill;
};

// The storage of a growing array of the pairs.
struct Scaleform_ArrayData {
    void Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(const void* heapAddress, size_t newSize);
    void Scaleform_ArrayData_PushBack_FillStyleType(const FillStyleType& value);

    FillStyleType* Data;
    size_t Size;
};

// Appends a copy of the value.
void Scaleform_ArrayData::Scaleform_ArrayData_PushBack_FillStyleType(const FillStyleType& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(this, Size + 1);
    new (&Data[Size - 1]) FillStyleType(val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Render_FillStyleType_AllocatorGH

// @f4 0x142321c20  Scaleform/gfx/GFx_Stream.h:330
// Buffered byte stream reader.
struct StreamReader
{
    void* vtable;           // 00
    uint64_t unk08;         // 08
    uint64_t unk10;         // 10
    uint64_t unk18;         // 18
    void* file;             // 20
    uint8_t currentByte;    // 28
    uint8_t unusedBits;     // 29
    uint16_t unk2A;         // 2A
    uint32_t unk2C;         // 2C
    uint64_t unk30;         // 30
    uint64_t unk38;         // 38
    uint64_t unk40;         // 40
    uint32_t unk48;         // 48
    uint32_t position;      // 4C
    uint32_t dataSize;      // 50
    uint32_t unk54;         // 54
    uint64_t unk58;         // 58
    uint8_t* buffer;        // 60

    void Align() { unusedBits = 0; }
    void Scaleform_GFx_Stream_PopulateBuffer1();
    void Scaleform_GFx_Stream_PopulateBuffer(int size);

    void EnsureBuffer(int size)
    {
        if (static_cast<int>(dataSize - position) < size)
            Scaleform_GFx_Stream_PopulateBuffer(size);
    }

    uint8_t ReadU8()
    {
        Align();
        if (static_cast<int>(dataSize - position) < 1)
            Scaleform_GFx_Stream_PopulateBuffer1();
        return buffer[position++];
    }

    uint16_t ReadU16()
    {
        Align();
        EnsureBuffer(2);
        uint16_t value = static_cast<uint16_t>(buffer[position]) | static_cast<uint16_t>(buffer[position + 1] << 8);
        position += 2;
        return value;
    }

    uint32_t Scaleform_GFx_Stream_ReadVariableCount();
};

uint32_t StreamReader::Scaleform_GFx_Stream_ReadVariableCount()
{
    uint32_t count = ReadU8();
    if (count == 0xFF)
        count = ReadU16();
    return count;
}

// @f4 0x142321cb0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_FillStyleType_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct FillStyleType
{
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142321cb0
template <>
void ArrayDataBase<Scaleform::Render::FillStyleType, AllocatorGH<Scaleform::Render::FillStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::FillStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::FillStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::FillStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::FillStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::FillStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_FillStyleType_AllocatorGH

// @f4 0x142321d50  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_StrokeStyleType_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned int Flags;
    float Miter;
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142321d50
template <>
void ArrayDataBase<Scaleform::Render::StrokeStyleType, AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::StrokeStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_StrokeStyleType_AllocatorGH

// @f4 0x142321df0  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_StrokeStyleType_AllocatorGH {
struct StrokeStyleType
{
    uint8_t unknown000[0x18];
    uint64_t pFill;
    uint64_t pDashes;
};

struct Scaleform_ArrayBase
{
    StrokeStyleType* Data_Data;
    uint64_t Data_Size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(Scaleform_ArrayBase* array, Scaleform_ArrayBase* other, uint64_t count);

void Scaleform_ArrayBase_Resize_StrokeStyleType_AllocatorGH(Scaleform_ArrayBase* array, uint64_t newSize)
{
    uint64_t oldCount = array->Data_Size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(array, array, newSize);
    if (newSize <= oldCount)
        return;
    StrokeStyleType* element = array->Data_Data + oldCount;
    for (uint64_t remaining = newSize - oldCount; remaining != 0; --remaining)
    {
        if (element)
        {
            element->pFill = 0;
            element->pDashes = 0;
        }
        ++element;
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_StrokeStyleType_AllocatorGH

// @f4 0x142321e60  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_StrokeStyleType_AllocatorGH {
struct StrokeStyleType
{
    uint8_t unknown000[0x18];
    uint64_t pFill;
    uint64_t pDashes;
};

struct Scaleform_ArrayData
{
    StrokeStyleType* Data;
    uint64_t Size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(Scaleform_ArrayData* array, Scaleform_ArrayData* other, uint64_t count);

void Scaleform_ArrayData_Resize_StrokeStyleType_AllocatorGH(Scaleform_ArrayData* array, uint64_t newSize)
{
    uint64_t oldCount = array->Size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(array, array, newSize);
    if (newSize <= oldCount)
        return;
    StrokeStyleType* element = array->Data + oldCount;
    for (uint64_t remaining = newSize - oldCount; remaining != 0; --remaining)
    {
        if (element)
        {
            element->pFill = 0;
            element->pDashes = 0;
        }
        ++element;
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_StrokeStyleType_AllocatorGH

// @f4 0x142321ed0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH {
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_ArrayDataBase_Reserve_FillStyleType(void* self, void* allocator, size_t newCapacity);

// One element of the array.  src: reasoned name
struct FillStyleType
{
    void* m_pField00;  // 0x00
    void* pFill;  // 0x08
};

// src: reasoned name — a growable array of elements.
struct Scaleform_ArrayDataBase
{
    FillStyleType* Data;    // 0x00
    size_t Size;      // 0x08
    size_t Policy;  // 0x10
};

// src: reasoned name — resizes the array, releasing the removed elements.
void Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(Scaleform_ArrayDataBase* self, void* pheapAddr, size_t newSize)
{
    size_t size = self->Size;
    if (newSize < size)
    {
        size_t count = size - newSize;
        FillStyleType* element = &self->Data[count + newSize - 1];
        while (count != 0)
        {
            if (element->pFill)
                Scaleform_RefCountImpl_Release(element->pFill);
            --element;
            --count;
        }

        if (newSize < self->Policy / 2)
            Scaleform_ArrayDataBase_Reserve_FillStyleType(self, pheapAddr, newSize);

        self->Size = newSize;
    }
    else if (newSize > self->Policy)
    {
        Scaleform_ArrayDataBase_Reserve_FillStyleType(self, pheapAddr, newSize + newSize / 4);
        self->Size = newSize;
    }
    else
    {
        self->Size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH

// @f4 0x142b245f0  Scaleform/kernel/SF_RefCount.h:402
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MorphCharacter()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

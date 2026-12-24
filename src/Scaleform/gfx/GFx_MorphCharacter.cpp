// Functions of Scaleform/gfx/GFx_MorphCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14231faf0
namespace ns_Scaleform_GFx_ConstShapeWithStyles_ctor_ShapeDataBase {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* Scaleform_GFx_ConstShapeWithStyles_vftable[];
void Scaleform_GFx_ShapeDataBase_ctor(Object* apThis);

Object* Scaleform_GFx_ConstShapeWithStyles_ctor_ShapeDataBase(Object* apThis)
{
	Scaleform_GFx_ShapeDataBase_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_ConstShapeWithStyles_vftable;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ConstShapeWithStyles_ctor_ShapeDataBase

// @f4 0x14231fb30
namespace ns_Scaleform_GFx_MorphCharacterDef_ctor {
extern "C" {
extern char Scaleform_GFx_Resource_vftable;
extern char Scaleform_GFx_MorphCharacterDef_vftable;
}

struct TargetObj {
    void* vtable;
    uint32_t counter;
    uint32_t reserved0c;
    uint64_t field10;
    uint32_t field18;
    uint32_t reserved1c;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
};

extern "C" TargetObj* Scaleform_GFx_MorphCharacterDef_ctor(volatile TargetObj* self)
{
    self->vtable = &Scaleform_GFx_Resource_vftable;
    (void)self->counter;
    (void)self->counter;
    self->counter = 1;
    self->field10 = 0;
    self->field18 = 0x40000;
    self->field20 = 0;
    self->vtable = &Scaleform_GFx_MorphCharacterDef_vftable;
    self->field28 = 0;
    self->field30 = 0;
    return (TargetObj*)self;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_ctor

// @f4 0x14231fb70
namespace ns_Scaleform_Array_dtor_Render_FillStyleType {
void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

void Scaleform_Array_dtor_Render_FillStyleType(void)
{
    Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();
    return;
}
}   // namespace ns_Scaleform_Array_dtor_Render_FillStyleType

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
namespace ns_Scaleform_ArrayBase_dtor_FillStyleType_AllocatorGH {
void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

void Scaleform_ArrayBase_dtor_FillStyleType_AllocatorGH(void)
{
    Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();
    return;
}
}   // namespace ns_Scaleform_ArrayBase_dtor_FillStyleType_AllocatorGH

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
namespace ns_Scaleform_ArrayData_dtor_Render_FillStyleType {
void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

void Scaleform_ArrayData_dtor_Render_FillStyleType(void)
{
    Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();
    return;
}
}   // namespace ns_Scaleform_ArrayData_dtor_Render_FillStyleType

// @f4 0x14231fbc0
namespace ns_Scaleform_ArrayData_dtor_Render_StrokeStyleType {
void Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH();

void Scaleform_ArrayData_dtor_Render_StrokeStyleType(void)
{
    Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH();
    return;
}
}   // namespace ns_Scaleform_ArrayData_dtor_Render_StrokeStyleType

// @f4 0x14231fbd0
namespace ns_Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH {
struct Counted;
void Scaleform_RefCountImpl_Release(Counted* object);

// A value with a counted object behind it.
struct Element {
    ~Element()
    {
        if (object) {
            Scaleform_RefCountImpl_Release(object);
        }
    }

    uint64_t value;
    Counted* object;
};

// The heap the arrays take their memory from; its thirteenth virtual function frees a block.
class MemoryHeap {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Ends count elements, from the last one down to the first.
inline void DestructArray(Element* elements, size_t count)
{
    elements += count - 1;
    for (size_t i = 0; i < count; ++i, --elements) {
        elements->~Element();
    }
}

// The storage of an array: its elements and how many there are.
struct ElementArray {
    void Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH();

    Element* data;
    size_t size;
};

// Ends all elements and gives the storage back.
void ElementArray::Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH()
{
    DestructArray(data, size);
    if (data) {
        Scaleform_Memory_pGlobalHeap->Free(data);
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_FillStyleType_AllocatorGH

// @f4 0x14231fc50
namespace ns_Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH {
struct Allocator;

struct Object
{
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

struct Owner
{
    Object* data;
    uint64_t count;
};

void Scaleform_RefCountImpl_Release(void* ptr);

struct Manager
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
    virtual void unk60(void* data);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH(Owner* owner)
{
    uint64_t count = owner->count;
    Object* entry = owner->data + count - 1;
    while (count != 0)
    {
        if (entry->unk20)
            Scaleform_RefCountImpl_Release(entry->unk20);
        if (entry->unk18)
            Scaleform_RefCountImpl_Release(entry->unk18);
        --entry;
        --count;
    }
    if (owner->data)
        (*reinterpret_cast<Manager**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_StrokeStyleType_AllocatorGH

// @f4 0x14231fce0
namespace ns_Scaleform_GFx_MorphCharacterDef_dtor {
// src: PC_PDB_2019 0x14231fce0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_Resource_vftable[];
extern uint8_t Scaleform_GFx_ShapeBaseCharacterDef_vftable[];
extern uint8_t Scaleform_GFx_MorphCharacterDef_vftable[];
void Scaleform_RefCountImpl_Release(uint8_t*);

void Scaleform_GFx_MorphCharacterDef_dtor(uint8_t* a0)
{
    *(uint64_t*)(a0) = (uint64_t)Scaleform_GFx_MorphCharacterDef_vftable;
    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(a0 + 0x30));
    }
    if ((*(uint64_t*)(a0 + 0x28) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(a0 + 0x28));
    }
    *(uint64_t*)(a0) = (uint64_t)Scaleform_GFx_ShapeBaseCharacterDef_vftable;
    if ((((uint64_t*)(a0 + 0x20))[0] != (uint64_t)0)) {
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x20) + 0x10) + 0x10))((*(uint64_t*)(a0 + 0x20) + (uint64_t)0x10));
    }
    *(uint64_t*)(a0) = (uint64_t)Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_dtor

// @f4 0x14231fd40
namespace ns_Scaleform_Ptr_Scaleform_GFx_ConstShapeWithStyles_operator_assign {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_Scaleform_GFx_ConstShapeWithStyles_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        Scaleform_RefCountImpl_Release(value1);
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    return arg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ConstShapeWithStyles_operator_assign

// @f4 0x14231fd90
namespace ns_Scaleform_GFx_MorphCharacterDef_scalar_deleting_dtor {
struct ConstShapeWithStyles;
struct ShapeBaseCharacterDef;
struct GFxObjectInterface;
struct GCInterface;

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

struct GCInterface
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
    virtual void* vf12(void*);
};

extern void* Scaleform_GFx_MorphCharacterDef_vftable;
extern void* __restrict Scaleform_GFx_ShapeBaseCharacterDef_vftable;
extern void* Scaleform_GFx_Resource_vftable;
extern GCInterface* Scaleform_Memory_pGlobalHeap;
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
        ((void(__fastcall*)(void*))((void**)vfptr[2])[2])(target);
    }
    self->base.vfptr = &Scaleform_GFx_Resource_vftable;
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->vf12(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_scalar_deleting_dtor

// @f4 0x14231fee0
namespace ns_Scaleform_GFx_MorphCharacterDef_ComputeGeometryHash {
// Returns zero.
int Scaleform_GFx_MorphCharacterDef_ComputeGeometryHash() { return 0; }
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_ComputeGeometryHash

// @f4 0x142320120
namespace ns_Scaleform_GFx_MorphCharacterDef_GetRectBoundsLocal {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
};

unsigned __int64 Scaleform_GFx_MorphCharacterDef_GetRectBoundsLocal(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V7();
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_GetRectBoundsLocal

// @f4 0x142320140
namespace ns_Scaleform_GFx_MorphCharacterDef_GetShape {
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void* Scaleform_GFx_MorphCharacterDef_GetShape();
};

// Returns the pointer stored at 0x28.
void* Unknown::Scaleform_GFx_MorphCharacterDef_GetShape()
{
    return unk28;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_GetShape

// @f4 0x142320150
namespace ns_Scaleform_GFx_MorphCharacterDef_IsEqualGeometry {
// Always false (a trivial override).
bool Scaleform_GFx_MorphCharacterDef_IsEqualGeometry()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_IsEqualGeometry

// @f4 0x142320160
namespace ns_Scaleform_GFx_MorphCharacterDef_NeedsResolving {
struct Scaleform_GFx_MorphCharacterDef_NeedsResolving_Part
{
    uint8_t unk00[0x18];
    uint8_t flags; // 0x18
};

// Reasoned: whether either part (0x28, 0x30) has flag 4.
struct Scaleform_GFx_MorphCharacterDef_NeedsResolving_Object
{
    bool Scaleform_GFx_MorphCharacterDef_NeedsResolving() const;

    uint8_t              unk00[0x28];
    Scaleform_GFx_MorphCharacterDef_NeedsResolving_Part* first;  // 0x28
    Scaleform_GFx_MorphCharacterDef_NeedsResolving_Part* second; // 0x30
};

bool Scaleform_GFx_MorphCharacterDef_NeedsResolving_Object::Scaleform_GFx_MorphCharacterDef_NeedsResolving() const
{
    if ((first->flags & 4) || (second->flags & 4))
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_NeedsResolving

// @f4 0x142320180
namespace ns_Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorGH {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(void* self, void* a, uint64_t count);
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

struct Cls {
    void* data;
    uint64_t size;
};

struct Elem {
    uint32_t unk00;
    uint32_t pad04;
    void* ptr08;
};

extern "C" void Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorGH(Cls* self, Elem* item)
{
    uint64_t count = self->size + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(self, self, count);
    uint64_t n = self->size;
    uint8_t* base = static_cast<uint8_t*>(self->data) - 0x10;
    Elem* slot = reinterpret_cast<Elem*>(base + (n << 4));
    if (slot != nullptr) {
        slot->unk00 = item->unk00;
        void* p = item->ptr08;
        if (p != nullptr) {
            Scaleform_RefCountImpl_AddRef(p);
        }
        slot->ptr08 = item->ptr08;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorGH

// @f4 0x1423201e0
namespace ns_Scaleform_ArrayData_PushBack_Render_FillStyleType_AllocatorGH {
// A counted object.
struct Counted {
    void Scaleform_RefCountImpl_AddRef() throw();
};

// A counted pointer.
struct CountedPointer {
    CountedPointer(const CountedPointer& other) throw()
    {
        if (other.object) {
            other.object->Scaleform_RefCountImpl_AddRef();
        }
        object = other.object;
    }

    Counted* object;
};

// A number together with a counted object.
struct NumberedObject {
    NumberedObject(const NumberedObject& other) throw() : number(other.number), object(other.object) {}

    uint32_t number;
    CountedPointer object;
};

// The storage of a growing array of the pairs.
struct NumberedObjectArray {
    void Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(const void* heapAddress, size_t newSize);
    void Scaleform_ArrayData_PushBack_FillStyleType(const NumberedObject& value);

    NumberedObject* data;
    size_t size;
};

// Appends a copy of the value.
void NumberedObjectArray::Scaleform_ArrayData_PushBack_FillStyleType(const NumberedObject& value)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(this, size + 1);
    new (&data[size - 1]) NumberedObject(value);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Render_FillStyleType_AllocatorGH

// @f4 0x142321c20
namespace ns_Scaleform_GFx_Stream_ReadVariableCount {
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
}   // namespace ns_Scaleform_GFx_Stream_ReadVariableCount

// @f4 0x142321cb0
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

// @f4 0x142321d50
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

// @f4 0x142321df0
namespace ns_Scaleform_ArrayBase_Resize_StrokeStyleType_AllocatorGH {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(ElementArray* array, ElementArray* other, uint64_t count);

void Scaleform_ArrayBase_Resize_StrokeStyleType_AllocatorGH(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_StrokeStyleType_AllocatorGH

// @f4 0x142321e60
namespace ns_Scaleform_ArrayData_Resize_StrokeStyleType_AllocatorGH {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(ElementArray* array, ElementArray* other, uint64_t count);

void Scaleform_ArrayData_Resize_StrokeStyleType_AllocatorGH(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_AllocatorGH(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_StrokeStyleType_AllocatorGH

// @f4 0x142321ed0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH {
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_ArrayDataBase_Reserve_FillStyleType(void* self, void* allocator, size_t newCapacity);

// One element of the array.  src: reasoned name
struct Element
{
    void* m_pField00;  // 0x00
    void* m_pField08;  // 0x08
};

// src: reasoned name — a growable array of elements.
struct Container
{
    Element* m_pData;    // 0x00
    size_t m_uSize;      // 0x08
    size_t m_uCapacity;  // 0x10
};

// src: reasoned name — resizes the array, releasing the removed elements.
void Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH(Container* self, void* allocator, size_t newSize)
{
    size_t size = self->m_uSize;
    if (newSize < size)
    {
        size_t count = size - newSize;
        Element* element = &self->m_pData[count + newSize - 1];
        while (count != 0)
        {
            if (element->m_pField08)
                Scaleform_RefCountImpl_Release(element->m_pField08);
            --element;
            --count;
        }

        if (newSize < self->m_uCapacity / 2)
            Scaleform_ArrayDataBase_Reserve_FillStyleType(self, allocator, newSize);

        self->m_uSize = newSize;
    }
    else if (newSize > self->m_uCapacity)
    {
        Scaleform_ArrayDataBase_Reserve_FillStyleType(self, allocator, newSize + newSize / 4);
        self->m_uSize = newSize;
    }
    else
    {
        self->m_uSize = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FillStyleType_AllocatorGH

// @f4 0x142b245f0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MorphCharacter {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_MorphCharacter

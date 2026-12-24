// Functions of Scaleform/kernel/heappt/HeapPT_SysAllocStatic in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14203aa40
namespace ns_Scaleform_SysAllocPaged_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_SysAllocPaged_vftable[];

Object* Scaleform_SysAllocPaged_ctor(Object* apArg1)
{
    apArg1->m0 = Scaleform_SysAllocPaged_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_SysAllocPaged_ctor

// @f4 0x14203aa50
namespace ns_Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic {
extern uint8_t Scaleform_SysAllocStatic_vftable[];
extern void Scaleform_SysAllocStatic_AddMemSegment(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_HeapPT_AllocLite_ctor(uint64_t, uint64_t);

uint64_t * Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic(uint64_t *argument1,int64_t argument2,uint64_t argument3,int64_t argument4, uint64_t argument5,int64_t argument6,uint64_t argument7,int64_t argument8, uint64_t argument9)
{
  uint64_t value1;

  argument1[1] = 0x1000;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_SysAllocStatic_vftable);
  value1 = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  argument1[0x2c] = 0;
  if (argument1 + 4 != (uint64_t *)0x0) {
    value1 = Scaleform_HeapPT_AllocLite_ctor((uint64_t)(argument1 + 4), (uint64_t)(0x1000));
  }
  argument1[3] = value1;
  if (argument2 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  if (argument4 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument5));
  }
  if (argument6 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument6), (uint64_t)(argument7));
  }
  if (argument8 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument8), (uint64_t)(argument9));
  }
  return argument1;
}
}   // namespace ns_Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic

// @f4 0x14203ab20
namespace ns_Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic_2 {
extern void* Scaleform_SysAllocStatic_vftable;

void* Scaleform_HeapPT_AllocLite_ctor(void* child);

struct Object {
    void* vftable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint8_t unk30[0x130];
    void* unk160;
};

Object* Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic_2(Object* self, void* arg)
{
    self->unk08 = arg;
    self->vftable = &Scaleform_SysAllocStatic_vftable;
    void* result = 0;
    uintptr_t child = (uintptr_t)self;
    child += 0x20;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk160 = 0;
    if (child)
        result = Scaleform_HeapPT_AllocLite_ctor((void*)child);
    self->unk18 = result;
    return self;
}
}   // namespace ns_Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic_2

// @f4 0x14203ab80
namespace ns_Scaleform_SysAllocPaged_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_SysAllocBase_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_SysAllocPaged_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_SysAllocBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_SysAllocPaged_scalar_deleting_dtor

// @f4 0x14203abb0
namespace ns_Scaleform_SysAllocStatic_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_SysAllocBase_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_SysAllocStatic_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_SysAllocStatic_scalar_deleting_dtor

// @f4 0x14203abe0
namespace ns_Scaleform_SysAllocStatic_AddMemSegment {
namespace Scaleform {

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
};

namespace HeapPT {
    struct TreeSeg {
        unsigned __int64 dummy[4];
        void* Buffer;
        unsigned __int64 Size;
        unsigned __int64 UseCount;
        unsigned __int64 pad;
    };

    class AllocLite {
    public:
        void InitSegment(TreeSeg* seg);
    };
}

class SysAllocStatic : public SysAllocPaged {
public:
    enum { MaxSegments = 4 };

    // src: PC_PDB_2019 0x14203abe0
    void AddMemSegment(void* mem, unsigned __int64 size);

    unsigned __int64 MinSize;
    unsigned __int64 NumSegments;
    HeapPT::AllocLite* pAllocator;
    unsigned __int64 PrivateData[8];
    unsigned __int64 Segments[MaxSegments][8];
    unsigned __int64 TotalSpace;
};

void SysAllocStatic::AddMemSegment(void* mem, unsigned __int64 size)
{
    unsigned __int64 segMem = ((unsigned __int64)mem + MinSize - 1) & ~(MinSize - 1);
    unsigned __int64 segEnd = ((unsigned __int64)mem + size) & ~(MinSize - 1);
    if (NumSegments < MaxSegments)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)&Segments[NumSegments];
        seg->Buffer = (void*)segMem;
        seg->Size = segEnd - segMem;
        seg->UseCount = 0;
        TotalSpace += seg->Size;
        pAllocator->InitSegment(seg);
        NumSegments++;
    }
}

}
}   // namespace ns_Scaleform_SysAllocStatic_AddMemSegment

// @f4 0x14203ac50
namespace ns_Scaleform_SysAllocStatic_Alloc {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_HeapPT_AllocLite_Alloc(void*, void*, void*, void*);

void Scaleform_SysAllocStatic_Alloc(Object* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    Scaleform_HeapPT_AllocLite_Alloc(apArg1->m18, apArg2, apArg3, &tmp);
}
}   // namespace ns_Scaleform_SysAllocStatic_Alloc

// @f4 0x14203ac70
namespace ns_Scaleform_SysAllocPaged_AllocSysDirect {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_AllocSysDirect();
};

int BGSActionData::Scaleform_SysAllocPaged_AllocSysDirect() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_AllocSysDirect

// @f4 0x14203ac80
namespace ns_Scaleform_SysAllocStatic_Free {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_SysAllocStatic.cpp, SysAllocStatic::Free
// src: PC_PDB_2019 0x14203ac80

namespace Scaleform {

typedef uint64_t UPInt;
typedef uint8_t UByte;

namespace HeapPT {

struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    void*       Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    uint16_t    AlignShift;
    uint16_t    HeadBytes;
};

class AllocLite
{
public:
    void Free(TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);
};

} // HeapPT

class SysAllocStatic
{
public:
    virtual ~SysAllocStatic();
    virtual bool Free(void* ptr, UPInt size, UPInt alignment);

    UPInt               MinSize;
    UPInt               NumSegments;
    HeapPT::AllocLite*  pAllocator;
    UPInt               PrivateData[8];
    UPInt               Segments[4][8];
    UPInt               TotalSpace;
};

extern "C" void Scaleform_HeapPT_AllocLite_Free(HeapPT::AllocLite* allocator, HeapPT::TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);

bool SysAllocStatic::Free(void* ptr, UPInt size, UPInt alignment)
{
    UPInt i;
    for (i = 0; i < NumSegments; ++i)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)Segments[i];
        if ((UByte*)ptr >= seg->Buffer &&
            (UByte*)ptr <  seg->Buffer + seg->Size)
        {
            Scaleform_HeapPT_AllocLite_Free(pAllocator, seg, ptr, size, alignment);
            return true;
        }
    }
    return false;
}

} // Scaleform
}   // namespace ns_Scaleform_SysAllocStatic_Free

// @f4 0x14203ad00
namespace ns_Scaleform_SysAllocPaged_FreeSysDirect {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_SysAllocPaged_FreeSysDirect()
{
    return false;
}
}   // namespace ns_Scaleform_SysAllocPaged_FreeSysDirect

// @f4 0x14203ad10
namespace ns_Scaleform_SysAllocPaged_GetBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetBase();
};

int BGSActionData::Scaleform_SysAllocPaged_GetBase() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetBase

// @f4 0x14203ad20
namespace ns_Scaleform_SysAllocStatic_GetBase {
struct Slot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t count;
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
    Slot slots[1];
};

uint64_t Scaleform_SysAllocStatic_GetBase(Container* container)
{
    uint64_t result = ~0ULL;
    uint64_t count = container->count;
    if (count != 0)
    {
        Slot* slot = container->slots;
        do
        {
            if (slot->unk00 < result)
                result = slot->unk00;
            slot = (Slot*)((uint8_t*)slot + 0x40);
        } while (--count);
    }
    return result;
}
}   // namespace ns_Scaleform_SysAllocStatic_GetBase

// @f4 0x14203ad60
namespace ns_Scaleform_SysAllocPaged_GetFootprint {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetFootprint();
};

int BGSActionData::Scaleform_SysAllocPaged_GetFootprint() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetFootprint

// @f4 0x14203ad70
namespace ns_Scaleform_SysAllocStatic_GetFootprint {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* Scaleform_SysAllocStatic_GetFootprint(Object* apArg1)
{
    return apArg1->m160;
}
}   // namespace ns_Scaleform_SysAllocStatic_GetFootprint

// @f4 0x14203ad80
namespace ns_Scaleform_HeapPT_AllocLite_GetFreeBytes {
// src: PC_PDB_2019 0x14203ad80
//
// Returns the number of free bytes in the allocator's block granule.

namespace Scaleform {
    namespace HeapPT {
        class AllocLite {
        public:
            unsigned __int64 MinShift;     // +0x00
            unsigned __int64 MinSize;      // +0x08
            unsigned __int64 MinMask;      // +0x10
            void* SizeTree;                // +0x18
            void* AddrTree;                // +0x20
            unsigned __int64 FreeBlocks;   // +0x28

            unsigned __int64 GetFreeBytes() const;
        };
    }
}

unsigned __int64 Scaleform::HeapPT::AllocLite::GetFreeBytes() const
{
    return FreeBlocks << MinShift;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_GetFreeBytes

// @f4 0x14203ad90
namespace ns_Scaleform_SysAllocStatic_GetInfo {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};


int Scaleform_SysAllocStatic_GetInfo(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m18->m8;
    apArg2->m28 = 1;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m0 = value;
    return 0;
}
}   // namespace ns_Scaleform_SysAllocStatic_GetInfo

// @f4 0x14203adb0
namespace ns_Scaleform_HeapPT_AllocLite_GetMinSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HeapPT_AllocLite_GetMinSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HeapPT_AllocLite_GetMinSize()
{
    return form;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_GetMinSize

// @f4 0x14203adc0
namespace ns_Scaleform_SysAllocPaged_GetSize {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetSize();
};

int BGSActionData::Scaleform_SysAllocPaged_GetSize() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetSize

// @f4 0x14203add0
namespace ns_Scaleform_SysAllocStatic_GetSize {
// src: PC_PDB_2019 0x14203add0
namespace Scaleform
{

namespace HeapPT
{
// One aligned block of system memory the static allocator hands out.
struct TreeSeg
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 Size;      // 0x28
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};
} // namespace HeapPT

class SysAllocStatic
{
public:
    virtual unsigned __int64 GetSize() const;

private:
    unsigned __int64       MinSize;          // 0x08
    unsigned __int64       NumSegments;      // 0x10
    void*                  pAllocator;       // 0x18
    unsigned __int64       PrivateData[8];   // 0x20
    HeapPT::TreeSeg        Segments[4];      // 0x60
    unsigned __int64       TotalSpace;       // 0x160
};

// Total size of the memory the active segments cover.
unsigned __int64 SysAllocStatic::GetSize() const
{
    unsigned __int64 i;
    unsigned __int64 s = 0;

    for (i = 0; i < NumSegments; ++i)
    {
        s += Segments[i].Size;
    }
    return s;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_SysAllocStatic_GetSize

// @f4 0x14203ae40
namespace ns_Scaleform_SysAllocPaged_GetUsedSpace {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetUsedSpace();
};

int BGSActionData::Scaleform_SysAllocPaged_GetUsedSpace() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetUsedSpace

// @f4 0x14203ae50
namespace ns_Scaleform_SysAllocStatic_GetUsedSpace {
struct UnkInner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct UnkObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    UnkInner* unk18;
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
};

uint64_t Scaleform_SysAllocStatic_GetUsedSpace(UnkObject* obj)
{
    UnkInner* inner = obj->unk18;
    uint64_t shift = inner->unk00;
    uint64_t amount = inner->unk28;
    return obj->unk160 - (amount << shift);
}
}   // namespace ns_Scaleform_SysAllocStatic_GetUsedSpace

// @f4 0x14203ae70
namespace ns_Scaleform_SysAllocPaged_ReallocInPlace {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_SysAllocPaged_ReallocInPlace()
{
    return false;
}
}   // namespace ns_Scaleform_SysAllocPaged_ReallocInPlace

// @f4 0x14203ae80
namespace ns_Scaleform_SysAllocStatic_ReallocInPlace {
namespace Scaleform
{
namespace HeapPT
{
struct TreeSeg;

class AllocLite
{
public:
    enum ReallocResult { Realloc_Failed, Realloc_Ok, Realloc_Moved };
    ReallocResult ReallocInPlace(TreeSeg* seg, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);
};
}

class SysAllocPaged
{
public:
    virtual void Slot0();
};

class SysAllocStatic : public SysAllocPaged
{
public:
    struct Segment
    {
        char TreeSegHdr[0x20];
        unsigned __int64 Start;
        unsigned __int64 Size;
        char Extra[0x10];
    };

    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);

    unsigned __int64 MinSize;           // 0x08
    unsigned __int64 NumSegments;       // 0x10
    HeapPT::AllocLite* pAllocator;      // 0x18
    unsigned __int64 PrivateData[8];    // 0x20
    Segment Segments[4];                // 0x60
    unsigned __int64 TotalSpace;        // 0x160
};

// src: PC_PDB_2019 0x14203ae80
bool SysAllocStatic::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment)
{
    for (unsigned __int64 i = 0; i < NumSegments; ++i)
    {
        Segment& seg = Segments[i];
        if ((unsigned __int64)oldPtr >= seg.Start && (unsigned __int64)oldPtr < seg.Start + seg.Size)
            return pAllocator->ReallocInPlace((HeapPT::TreeSeg*)&seg, oldPtr, oldSize, newSize, alignment) < HeapPT::AllocLite::Realloc_Moved;
    }
    return false;
}
}
}   // namespace ns_Scaleform_SysAllocStatic_ReallocInPlace

// @f4 0x14203af20
namespace ns_Scaleform_SysAllocPaged_VisitMem {
// Empty stub: returns immediately without touching any state.
void Scaleform_SysAllocPaged_VisitMem() {
}
}   // namespace ns_Scaleform_SysAllocPaged_VisitMem

// @f4 0x14203af30
namespace ns_Scaleform_SysAllocStatic_VisitMem {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_HeapPT_AllocLite_VisitMem(void*, void*, int);

void Scaleform_SysAllocStatic_VisitMem(Object* apArg1, void* apArg2)
{
    Scaleform_HeapPT_AllocLite_VisitMem(apArg1->m18, apArg2, 1);
}
}   // namespace ns_Scaleform_SysAllocStatic_VisitMem

// @f4 0x14203af40
namespace ns_Scaleform_SysAllocPaged_VisitSegments {
// Empty stub: returns immediately without touching any state.
void Scaleform_SysAllocPaged_VisitSegments() {
}
}   // namespace ns_Scaleform_SysAllocPaged_VisitSegments

// Functions of Scaleform/render/Renderer2DImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x142323070
namespace ns_Scaleform_Render_Viewport_GetClippedRect_int {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

template<typename T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T x, T y, const Size<T>& sz)
    {
        x1 = x;
        y1 = y;
        x2 = x + sz.Width;
        y2 = y + sz.Height;
    }

    void Clear() { SetRect(0, 0, Size<T>(0, 0)); }

    bool IntersectRect(Rect* result, const Rect& r) const
    {
        if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
        {
            result->x1 = (x1 > r.x1) ? x1 : r.x1;
            result->x2 = (x2 > r.x2) ? r.x2 : x2;
            result->y1 = (y1 > r.y1) ? y1 : r.y1;
            result->y2 = (y2 > r.y2) ? r.y2 : y2;
            return true;
        }
        return false;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    enum
    {
        View_UseScissorRect   = 0x04,
        View_Orientation_R90  = 0x10,
        View_Orientation_L90  = 0x30,
        View_Orientation_Mask = 0x30
    };

    int GetOrientation() const { return (int)(Flags & View_Orientation_Mask); }

    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The viewport rectangle (width and height swapped for 90-degree orientations when orient is set) clipped to the
// buffer and, when enabled, the scissor rectangle; false (and an empty rectangle) when nothing is left.
// src: PC_PDB_2019 0x142323070
template<typename T>
bool Viewport::GetClippedRect(Rect<T>* prect, bool orient) const
{
    T w;
    T h;
    switch (orient ? GetOrientation() : 0)
    {
    case View_Orientation_R90:
    case View_Orientation_L90:
        w = Height;
        h = Width;
        break;
    default:
        h = Height;
        w = Width;
        break;
    }

    Rect<T> bufferRect(0, 0, BufferWidth, BufferHeight);
    Rect<T> viewRect(Left, Top, Left + w, Top + h);
    if (!viewRect.IntersectRect(prect, bufferRect))
    {
        prect->Clear();
        return false;
    }

    if (Flags & View_UseScissorRect)
    {
        Rect<T> scissorRect(ScissorLeft, ScissorTop, ScissorLeft + ScissorWidth, ScissorTop + ScissorHeight);
        if (!prect->IntersectRect(prect, scissorRect))
        {
            prect->Clear();
            return false;
        }
    }
    return true;
}

template bool Viewport::GetClippedRect<int>(Rect<int>* prect, bool orient) const;

}
}
}   // namespace ns_Scaleform_Render_Viewport_GetClippedRect_int

// @f4 0x142323310
namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_HAL_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_HAL_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_ctor

// @f4 0x142323420
namespace ns_Scaleform_Render_MeshGenerator_ctor {
namespace Scaleform {

class MemoryHeap;

namespace Render {

class LinearHeap
{
public:
    LinearHeap(MemoryHeap* heap, uint64_t pageSize = 0x2000) throw()
        : pHeap(heap), PageSize(pageSize), pRootPage(0), pCurPage(0), pCurPos(0) {}

    MemoryHeap* pHeap;
    uint64_t PageSize;
    void* pRootPage;
    void* pCurPage;
    void* pCurPos;
};

class Tessellator
{
public:
    Tessellator(LinearHeap* heap1, LinearHeap* heap2) throw();
    char data[0x568];
};

class Stroker
{
public:
    Stroker(LinearHeap* heap) throw();
    char data[0x58];
};

class StrokeSorter
{
public:
    StrokeSorter(LinearHeap* heap) throw();
    char data[0xd0];
};

class Hairliner
{
public:
    Hairliner(LinearHeap* heap) throw();
    char data[0x2a0];
};

class StrokerAA
{
public:
    StrokerAA(LinearHeap* heap) throw();
    char data[0xd8];
};

struct MeshGenerator
{
    // src: PC_PDB_2019 0x142323420
    MeshGenerator(MemoryHeap* h) throw();

    LinearHeap Heap1;
    LinearHeap Heap2;
    LinearHeap Heap3;
    LinearHeap Heap4;
    Tessellator mTess;
    Stroker mStroker;
    StrokeSorter mStrokeSorter;
    Hairliner mHairliner;
    StrokerAA mStrokerAA;
};

MeshGenerator::MeshGenerator(MemoryHeap* h) throw()
    : Heap1(h), Heap2(h), Heap3(h), Heap4(h),
      mTess(&Heap1, &Heap2),
      mStroker(&Heap3),
      mStrokeSorter(&Heap4),
      mHairliner(&Heap3),
      mStrokerAA(&Heap3)
{
}

}
}
}   // namespace ns_Scaleform_Render_MeshGenerator_ctor

// @f4 0x142323510
namespace ns_Scaleform_Render_MeshKeyManager_ctor {
struct Object
{
    void* volatile vtable; // +0x0
    uint32_t refCount; // +0x8
};

struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_MeshKeyManager_vftable[];
void Scaleform_Lock_ctor(__int64, int);

__int64 Scaleform_Render_MeshKeyManager_ctor(__int64 selfAddr, __int64 heap)
{
    Object* self = (Object*)selfAddr;
    (&self->vtable)[0] = (void*)Scaleform_RefCountImplCore_vftable;
    void* derivedVtable = (void*)Scaleform_Render_MeshKeyManager_vftable;
    (&self->vtable)[0] = derivedVtable;
    (&self->refCount)[0] = 1;
    __int64 lockAddr = (__int64)(selfAddr + (__int64)16);
    unsigned int noFlags = (unsigned int)((unsigned int)0);
    Scaleform_Lock_ctor((__int64)(lockAddr), (int)((int)(noFlags)));
    __int64 node = (__int64)(selfAddr + (__int64)56);
    __int64 nullNode = (unsigned int)((unsigned int)0);
    __int64 adjustedNode = nullcast_down8(node);
    *(__int64*)((char*)(node) + 8) = (__int64)(adjustedNode);
    *(__int64*)((char*)(node)) = (__int64)(adjustedNode);
    __int64 nextNode = (__int64)(node + (__int64)16);
    __int64 prevNode = (__int64)(node + (__int64)8);
    __int64 resultNode = (__int64)((nextNode != (__int64)0) ? prevNode : nullNode);
    *(__int64*)((char*)(nextNode)) = (__int64)(resultNode);
    *(__int64*)((char*)(node) + 24) = (__int64)(resultNode);
    *(__int64*)((char*)(selfAddr) + 88) = (__int64)(heap);
    return (__int64)(selfAddr);
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_ctor

// @f4 0x1423239d0
namespace ns_Scaleform_Render_StrokeGenerator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x57];
    bool ma8; // +0xa8
    uint8_t pada9[0xcf];
    void* m178; // +0x178
    void* m180; // +0x180
    void* m188; // +0x188
    void* m190; // +0x190
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    void* __restrict m1a8; // +0x1a8
    void* __restrict m1b0; // +0x1b0
    void* m1b8; // +0x1b8
    void* m1c0; // +0x1c0
    void* m1c8; // +0x1c8
};

extern uint8_t Scaleform_Render_VertexPath_vftable[];
void Scaleform_Render_StrokeSorter_ctor(void*, void*);
void Scaleform_Render_Stroker_ctor(void*, Object*);

Object* Scaleform_Render_StrokeGenerator_ctor(Object* apArg1, void* __restrict apArg2)
{
    apArg1->m8 = 0x2000;
    apArg1->m0 = apArg2;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = apArg2;
    (&apArg1->m30)[0] = 0x2000;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m48)[0] = 0;
    Scaleform_Render_Stroker_ctor(&apArg1->m50, apArg1);
    Scaleform_Render_StrokeSorter_ctor(&apArg1->ma8, &apArg1->m28);
    (&apArg1->m178)[0] = Scaleform_Render_VertexPath_vftable;
    apArg1->m188 = 0;
    apArg1->m190 = 0;
    (&apArg1->m198)[0] = 0;
    apArg1->m1a0 = 0;
    (&apArg1->m180)[0] = apArg1;
    apArg1->m1b0 = 0;
    apArg1->m1b8 = 0;
    (&apArg1->m1c0)[0] = 0;
    apArg1->m1c8 = 0;
    apArg1->m1a8 = apArg1;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_StrokeGenerator_ctor

// @f4 0x142323b40
namespace ns_Scaleform_Render_TreeCacheRoot_ctor {
struct Allocator;

struct Sub
{
    void* unk00;
    void* unk08;
};

struct Object2
{
    void* first;
    void* second;
};

struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t self;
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
    Sub sub;
    void* unk80;
    void* unk88;
    uint32_t unk90;
    uint32_t unk94;
    void* unk98;
    void* unkA0;
    void* unkA8;
    uint64_t unkB0;
    void* unkB8;
    uint8_t unkC0;
    uint8_t unkC1;
    uint8_t unkC2;
    uint8_t unkC3;
    uint8_t unkC4;
    uint8_t unkC5;
    uint8_t unkC6;
    uint8_t unkC7;
    void* unkC8;
    uint32_t unkD0;
    uint32_t unkD4;
    void* unkD8;
    void* unkE0;
    Object2 pairs[16];
};

struct Manager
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
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void* unk78(Object* object) = 0;
};

extern void* Scaleform_Render_TreeCacheContainer_vftable;
extern void* Scaleform_Render_TreeCacheRoot_vftable;
extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_TreeCacheNode_ctor(Object* object, void* arg5, void* arg2, void* arg4);

Object* Scaleform_Render_TreeCacheRoot_ctor(Object* object, void* arg2, void* arg3, void* arg4, void* arg5)
{
    Scaleform_Render_TreeCacheNode_ctor(object, arg5, arg2, arg4);

    object->vtable = &Scaleform_Render_TreeCacheContainer_vftable;
    Sub* sub = &object->sub;
    void* anchor = sub ? static_cast<void*>(reinterpret_cast<char*>(sub) - 8) : 0;
    sub->unk00 = anchor;
    sub->unk08 = anchor;
    object->unk80 = 0;
    object->unk88 = 0;
    object->unk90 = 0x80000000u;
    object->unk98 = arg3;

    (&object->vtable)[0] = &Scaleform_Render_TreeCacheRoot_vftable;
    object->unkA0 = 0;
    object->unkA8 = 0;
    object->unkB8 = 0;
    object->unkC0 = 0;

    void* result = (*reinterpret_cast<Manager**>(&Scaleform_Memory_pGlobalHeap))->unk78(object);

    object->unkD0 = 0;
    object->unkC8 = object->pairs;
    object->unkD4 = 0x20;
    object->unkE0 = 0;
    object->unkD8 = result;

    for (uint32_t index = 0; index < 16; ++index) {
        object->pairs[index].first = object->unkE0;
        object->pairs[index].second = object->unkE0;
    }

    (&object->self)[0] = reinterpret_cast<uint64_t>(object);
    object->unk88 = 0;
    object->unk80 = 0;
    object->unk90 = 0;

    return object;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_ctor

// @f4 0x142323cc0
namespace ns_Scaleform_HashSet_dtor_Renderer2DImpl {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_Renderer2DImpl(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_Renderer2DImpl

// @f4 0x142323d20
namespace ns_Scaleform_HashSet_dtor_Renderer2DImpl_2 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_Renderer2DImpl_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_Renderer2DImpl_2

// @f4 0x142323d80
namespace ns_Scaleform_HashSetBase_dtor_Renderer2DImpl {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_Renderer2DImpl(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_Renderer2DImpl

// @f4 0x142323de0
namespace ns_Scaleform_HashSetBase_dtor_Renderer2DImpl_2 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_Renderer2DImpl_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_Renderer2DImpl_2

// @f4 0x142323e40
namespace ns_Scaleform_HashSetLH_dtor_Renderer2DImpl {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_Renderer2DImpl(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_Renderer2DImpl

// @f4 0x142323ea0
namespace ns_Scaleform_HashSetLH_dtor_Renderer2DImpl_2 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_Renderer2DImpl_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_Renderer2DImpl_2

// @f4 0x142323f60
namespace ns_Scaleform_Render_MeshGenerator_dtor {
struct Member28
{
	char data[0x28];
};

struct Member50
{
	char data[0x28];
};

struct Member78
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	Member50 k50;
	Member78 k78;
	void** pVtablea0;
	char pada8[0x560];
	void** pVtable608;
	char pad610[0x50];
	void** pVtable660;
	char pad668[0xc8];
	void** pVtable730;
	char pad738[0x298];
	void** pVtable9d0;
};
extern void* Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(void* apThis);

void Scaleform_Render_MeshGenerator_dtor(Object* apThis)
{
	apThis->pVtable9d0 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable730 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable660 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable608 = Scaleform_Render_TessBase_vftable;
	apThis->pVtablea0 = Scaleform_Render_TessBase_vftable;
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->k78);
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->k50);
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->k28);
	Scaleform_Render_LinearHeap_ClearAndRelease(apThis);
}
}   // namespace ns_Scaleform_Render_MeshGenerator_dtor

// @f4 0x142323fc0
namespace ns_Scaleform_Render_MeshKeyManager_dtor {
// Vtable of the derived object.  src: reasoned name
extern "C" char Scaleform_Render_MeshKeyManager_vftable[];

// Releases the object's resources.  src: reasoned name
void Scaleform_Render_MeshKeyManager_DestroyAllKeys(void* self);

// Destroys the array member at +0x10.  src: reasoned name
void Scaleform_Lock_dtor(void* member);

// Base destructor.  src: reasoned name
void Scaleform_RefCountImplCore_dtor(void* self);

// Object torn down here.  src: reasoned name
struct Teardown {
    void** vtable;      // +0
    char pad008[8];
    void* member10;     // +0x10
};

// Tears the object down: derived vtable, member, then the base destructor.  src: reasoned name
void Scaleform_Render_MeshKeyManager_dtor(Teardown* self)
{
    self->vtable = (void**)Scaleform_Render_MeshKeyManager_vftable;
    Scaleform_Render_MeshKeyManager_DestroyAllKeys(self);
    Scaleform_Lock_dtor(&self->member10);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_dtor

// @f4 0x142323ff0
namespace ns_Scaleform_Render_PrimitiveFillManager_dtor {
class HandleManager;

class Manager
{
public:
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
    virtual void unk60(void* block);
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }

            ((Manager*)Scaleform_Memory_pGlobalHeap)->unk60(table);
            table = 0;
        }
    }
};

struct Object
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    TableRef second;
    TableRef first;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern const char Scaleform_Render_PrimitiveFillManager_vftable;

void Scaleform_RefCountImplCore_dtor(void* object);

void Scaleform_Render_PrimitiveFillManager_dtor(Object* object)
{
    object->vtable = &Scaleform_Render_PrimitiveFillManager_vftable;
    object->first.Clear();
    object->second.Clear();
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_dtor

// @f4 0x142324210
namespace ns_Scaleform_Render_StrokeGenerator_dtor {
struct Member28
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	void** pVtable50;
	char pad58[0x50];
	void** pVtablea8;
	char padb0[0xc8];
	void** pVtable178;
};
extern void* Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(void* apThis);

void Scaleform_Render_StrokeGenerator_dtor(Object* apThis)
{
	apThis->pVtable178 = Scaleform_Render_TessBase_vftable;
	apThis->pVtablea8 = Scaleform_Render_TessBase_vftable;
	apThis->pVtable50 = Scaleform_Render_TessBase_vftable;
	Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->k28);
	Scaleform_Render_LinearHeap_ClearAndRelease(apThis);
}
}   // namespace ns_Scaleform_Render_StrokeGenerator_dtor

// @f4 0x142324330
namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphCache_operator_assign

// @f4 0x142324370
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_operator_assign

// @f4 0x1423243d0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2DImpl {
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2DImpl(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2DImpl

// @f4 0x142324410
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2DImpl_2 {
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2DImpl_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2DImpl_2

// @f4 0x142324450
namespace ns_Scaleform_Render_HALNotify_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *Scaleform_Render_HALNotify_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_HALNotify_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_HALNotify_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_Scaleform_Render_HALNotify_scalar_deleting_dtor

// @f4 0x142324480
namespace ns_Scaleform_Render_MeshKeyManager_scalar_deleting_dtor {
struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    const void* const* dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

struct ResourceState;

struct Resource
{
    const void* vtable;
    uintptr_t resourceFlags;

    ResourceState& State() { return *reinterpret_cast<ResourceState*>(this + 1); }
    Resource* Scaleform_Render_MeshKeyManager_scalar_deleting_dtor(uint32_t deleteFlags);
};

extern const void* Scaleform_Render_MeshKeyManager_vftable;
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_MeshKeyManager_DestroyAllKeys(Resource* resource);
void Scaleform_Lock_dtor(ResourceState* state);
void Scaleform_RefCountImplCore_dtor(Resource* resource);

Resource* Resource::Scaleform_Render_MeshKeyManager_scalar_deleting_dtor(uint32_t deleteFlags)
{
    vtable = &Scaleform_Render_MeshKeyManager_vftable;
    Scaleform_Render_MeshKeyManager_DestroyAllKeys(this);
    Scaleform_Lock_dtor(&State());
    Scaleform_RefCountImplCore_dtor(this);
    if (deleteFlags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_scalar_deleting_dtor

// @f4 0x1423244e0
namespace ns_Scaleform_Render_PrimitiveFillManager_scalar_deleting_dtor {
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_PrimitiveFillManager_dtor(void* apThis);

void* Scaleform_Render_PrimitiveFillManager_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_PrimitiveFillManager_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_scalar_deleting_dtor

// @f4 0x142324520
namespace ns_Scaleform_Render_Renderer2DImpl_scalar_deleting_dtor {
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Renderer2DImpl_dtor(void* apThis);

void* Scaleform_Render_Renderer2DImpl_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_Renderer2DImpl_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_scalar_deleting_dtor

// @f4 0x142324560
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_scalar_deleting_dtor {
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_scalar_deleting_dtor

// @f4 0x1423245a0
namespace ns_Scaleform_Render_TessBase_scalar_deleting_dtor {
extern void* Scaleform_Render_TessBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_TessBase_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_TessBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TessBase_scalar_deleting_dtor

// @f4 0x1423245d0
namespace ns_Scaleform_Render_TreeCacheRoot_scalar_deleting_dtor {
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TreeCacheRoot_dtor(void* apThis);

void* Scaleform_Render_TreeCacheRoot_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_TreeCacheRoot_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeCacheRoot_scalar_deleting_dtor

// @f4 0x142324610
namespace ns_Scaleform_Render_VertexPath_scalar_deleting_dtor {
extern void* Scaleform_Render_TessBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_VertexPath_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_TessBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_VertexPath_scalar_deleting_dtor

// @f4 0x142324640
namespace ns_Scaleform_Render_Renderer2DImpl_AddComplexMeshToUpdateList {
void Scaleform_Render_Renderer2DImpl_AddComplexMeshToUpdateList(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>((arg1 + 0xe18));
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (arg1 + 0xe18);
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>((arg1 + 0xe18));
        *reinterpret_cast<uint64_t*>(value5 + 0x8) = arg2;
        *reinterpret_cast<uint64_t*>((arg1 + 0xe18)) = arg2;
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_AddComplexMeshToUpdateList

// @f4 0x142324670
namespace ns_Scaleform_Render_HAL_AddNotify {
uint64_t Scaleform_Render_HAL_AddNotify(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = arg1 + 0x10;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value4 + 0x10) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return value4;
}
}   // namespace ns_Scaleform_Render_HAL_AddNotify

// @f4 0x142324690
namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_Back {
// Array stored in pages of 16 pointer-sized items.
struct PagedArray
{
    void* unk00;
    size_t size;
    size_t unk10;
    size_t unk18;
    void*** pages;

    void*& Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_Back();
};

// Returns the last item.
void*& PagedArray::Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_Back()
{
    size_t index = size - 1;
    return pages[index >> 4][index & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Scaleform_Render_VertexBasic_4_16_Back

// @f4 0x1423246b0
namespace ns_Scaleform_Render_Renderer2DImpl_BeginDisplay {
struct Handle
{
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

struct Settings
{
    uint32_t values[11];
};

struct Owner
{
    char pad000[0x50];
    void* registry;             // 0x50
    char pad058[0xe28 - 0x58];
    Settings settings;   // 0xE28
};

void Scaleform_Render_HAL_BeginDisplay(void* registry, Handle handle);

// Registers the handle and stores the settings block.
void Scaleform_Render_Renderer2DImpl_BeginDisplay(Owner* owner, const Handle* handle, const Settings* settings)
{
    Scaleform_Render_HAL_BeginDisplay(owner->registry, *handle);
    owner->settings = *settings;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_BeginDisplay

// @f4 0x142324750
namespace ns_Scaleform_Render_Renderer2DImpl_BeginFrame {
extern "C" void Scaleform_Render_MeshKeyManager_ProcessKillList(void* self);
extern "C" void Scaleform_Render_GlyphCache_OnBeginFrame(void* self);

struct Cls {
    uint8_t unk00[0x50];
    void* unk50;
    uint8_t unk58[0xdd0 - 0x58];
    void* unkdd0;
    void* unkdd8;
};

extern "C" void Scaleform_Render_Renderer2DImpl_BeginFrame(Cls* self)
{
    Scaleform_Render_MeshKeyManager_ProcessKillList(self->unkdd0);
    if (self->unkdd8 != nullptr) {
        Scaleform_Render_GlyphCache_OnBeginFrame(self->unkdd8);
    }
    void** vtbl = *reinterpret_cast<void***>(self->unk50);
    reinterpret_cast<void(*)(void*)>(vtbl[5])(self->unk50);
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_BeginFrame

// @f4 0x142324b60
namespace ns_Scaleform_Render_Renderer2DImpl_EndDisplay {
struct Object;

struct Memberd48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	char pad58[0xcf0];
	Memberd48_Object kd48;
};

void Scaleform_Render_HAL_EndDisplay(unsigned __int64);
void Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze(void*, unsigned int);

void Scaleform_Render_Renderer2DImpl_EndDisplay(Object* apThis)
{
	Scaleform_Render_HAL_EndDisplay(apThis->u50);
	Scaleform_Render_MatrixPoolImpl_MatrixPool_MemorySqueeze(&apThis->kd48, 0);
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndDisplay

// @f4 0x142324b90
namespace ns_Scaleform_Render_Renderer2DImpl_EndFrame {
struct Helper
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Shutdown(); // slot 6
};

struct Part;

void Scaleform_Render_GlyphCache_OnEndFrame(Part* part);

struct Object
{
    void Scaleform_Render_Renderer2DImpl_EndFrame();
    void Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify();

    uint8_t           unk000[0x50];
    Helper* helper; // 0x50
    uint8_t           unk058[0xD80];
    Part*   part;   // 0xDD8
};

// Shuts the helper down, then releases the part when there is one.
void Object::Scaleform_Render_Renderer2DImpl_EndFrame()
{
    helper->Shutdown();
    Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify();
    if (part)
    {
        Scaleform_Render_GlyphCache_OnEndFrame(part);
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndFrame

// @f4 0x142324e90
namespace ns_Scaleform_Render_Renderer2DImpl_EntryDestroy {
class DispatchInterface_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void Scaleform_Render_Renderer2DImpl_EntryDestroy(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
    return;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EntryDestroy

// @f4 0x142324ec0
namespace ns_Scaleform_Render_Renderer2DImpl_EntryFlush {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
    class Entry;
}

// src: PC_PDB_2019 0x142324ec0
class Renderer2DImpl
{
protected:
    // src: reasoned from the virtual dispatch order and entry lifetime.
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void EntryDestroy(ContextImpl::Entry* p);
    virtual void EntryFlush(ContextImpl::Entry* p);
};

// src: PC_PDB_2019 0x142324ec0
void Renderer2DImpl::EntryFlush(ContextImpl::Entry* p)
{
    EntryDestroy(p);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EntryFlush

// @f4 0x142324ed0
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute {
// Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute();
};

void Object::Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute()
{
    inner->Unk03();
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceCommand_Execute

// @f4 0x142324ee0
namespace ns_Scaleform_Render_Renderer2DImpl_FinishFrame {
// Scaleform_Render_Renderer2DImpl_FinishFrame: calls virtual function 7 of the object held at +0x50.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner* inner;  // 50

    void Scaleform_Render_Renderer2DImpl_FinishFrame();
};

void Object::Scaleform_Render_Renderer2DImpl_FinishFrame()
{
    inner->Unk07();
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_FinishFrame

// @f4 0x142324ef0
namespace ns_Scaleform_Render_Renderer2DImpl_ForceUpdateImages {
struct ListedObject;

// The links of an intrusive list; they point at the listed objects themselves.
struct ListLinks {
    ListedObject* prev;
    ListedObject* next;
};

// The polymorphic part of a listed object.
struct ListedObjectBase {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
};

// An object kept in the owner's list: vtable, list links, then its source.
struct ListedObject : ListedObjectBase, ListLinks {
    void* unk18;
    void* source;
};

void* Scaleform_Render_ContextImpl_Entry_GetContext(void* source);
void Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth(ListedObject* object);
void Scaleform_Render_TreeCacheRoot_UpdateTreeData(ListedObject* object);

// The owner of the list.
struct ListedObjectOwner {
    void Scaleform_Render_Renderer2DImpl_ForceUpdateImages(void* match);

    ListLinks& Objects() { return *reinterpret_cast<ListLinks*>(reinterpret_cast<char*>(this) + 0xe58); }
};

void Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes(ListedObjectOwner* owner, void* match);

// Shuts down every listed object whose source resolves to match (every object when match is null).
void ListedObjectOwner::Scaleform_Render_Renderer2DImpl_ForceUpdateImages(void* match) {
    Scaleform_Render_Renderer2DImpl_UpdateComplexMeshes(this, match);
    for (ListedObject* object = Objects().next; object != static_cast<ListedObject*>(&Objects());
         object = object->next) {
        if (!match || match == Scaleform_Render_ContextImpl_Entry_GetContext(object->source)) {
            object->Function12();
            Scaleform_Render_TreeCacheRoot_ChainUpdatesByDepth(object);
            Scaleform_Render_TreeCacheRoot_UpdateTreeData(object);
        }
    }
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_ForceUpdateImages

// @f4 0x142324f90
namespace ns_Scaleform_Render_Viewport_GetCullRectF {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}

    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    bool GetCullRectF(Rect<float>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The clipped viewport rectangle relative to the viewport's top-left corner, as floats; false when it is empty.
// src: PC_PDB_2019 0x142324f90
bool Viewport::GetCullRectF(Rect<float>* prect, bool orient) const
{
    Rect<int> r;
    if (!GetClippedRect(&r, orient))
    {
        return false;
    }
    prect->SetRect((float)(r.x1 - Left), (float)(r.y1 - Top), (float)(r.x2 - Left), (float)(r.y2 - Top));
    return true;
}

}
}
}   // namespace ns_Scaleform_Render_Viewport_GetCullRectF

// @f4 0x142b24630
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2DImpl {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2DImpl()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2DImpl

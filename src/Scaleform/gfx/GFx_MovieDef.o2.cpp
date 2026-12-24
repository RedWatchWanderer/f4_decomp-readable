// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <math.h>
#include <stdarg.h>
#include <new>

// @f4 0x1421f2440
namespace ns_Scaleform_GFx_ResourceHandle_ctor_Scaleform_GFx_Resource {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void Scaleform_GFx_Resource_AddRef(void*, void*);

void* Scaleform_GFx_ResourceHandle_ctor_Scaleform_GFx_Resource(Object* apArg1, void* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = apArg2;
    if (apArg2 != 0)
    {
        Scaleform_GFx_Resource_AddRef(apArg2, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceHandle_ctor_Scaleform_GFx_Resource

// @f4 0x1421f2480
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ResourceLocker_ctor {
struct TargetObject
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0xe4 - 0x08];
    int state;
    uint8_t unkE8[0x148 - 0xe8];
    CRITICAL_SECTION section;
};

struct Handle
{
    TargetObject* target;
};

Handle* Scaleform_GFx_MovieDataDef_LoadTaskData_ResourceLocker_ctor(Handle* handle, TargetObject* target)
{
    handle->target = 0;
    if (target->state < 2)
    {
        handle->target = target;
        EnterCriticalSection(&target->section);
    }
    return handle;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ResourceLocker_ctor

// @f4 0x1421f24e0
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_Scaleform_GFx_MovieDataDef_SceneInfo {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* arg);
void Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(void* dest, void* src, void* arg);

struct Source {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Dest {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

Dest* Scaleform_GFx_MovieDataDef_SceneInfo_ctor_Scaleform_GFx_MovieDataDef_SceneInfo(Dest* dest, Source* src)
{
    Scaleform_StringDH_CopyConstructHelper(dest, src, src->unk08);
    dest->unk10 = src->unk10;
    dest->unk14 = src->unk14;
    uint64_t* slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = src->unk30;
    Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(&dest->unk18, src->unk18, src->unk20);
    return dest;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_Scaleform_GFx_MovieDataDef_SceneInfo

// @f4 0x1421f2540
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_Scaleform_MemoryHeap_Scaleform_String_u_long {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

void Scaleform_StringDH_CopyConstructHelper(void*, void*, void*, int);

void* Scaleform_GFx_MovieDataDef_SceneInfo_ctor_Scaleform_MemoryHeap_Scaleform_String_u_long(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg3, apArg2, apArg4);
    apArg1->m10 = apArg4;
    (&apArg1->m10)[1] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_Scaleform_MemoryHeap_Scaleform_String_u_long

// @f4 0x1421f25a0
namespace ns_Scaleform_StringLH_ctor_Scaleform_StringLH {
void Scaleform_StringLH_CopyConstructHelper(void*);

void* Scaleform_StringLH_ctor_Scaleform_StringLH(void* apArg1)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_ctor_Scaleform_StringLH

// @f4 0x1421f25c0
namespace ns_Scaleform_StringLH_ctor_Scaleform_String {
void Scaleform_StringLH_CopyConstructHelper(void*);

void* Scaleform_StringLH_ctor_Scaleform_String(void* apArg1)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_ctor_Scaleform_String

// @f4 0x1421f25e0
namespace ns_Scaleform_GFx_ProgressHandler_TagInfo_ctor {
// src: PC_PDB_2019 0x1421f25e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class TagInfo
{
public:
    TagInfo(Scaleform::String const&, int, int, int, int);

    Scaleform::String FileUrl;   // 00
    int TagType;   // 08
    int TagOffset;   // 0C
    int TagLength;   // 10
    int TagDataOffset;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::TagInfo::TagInfo(Scaleform::String const& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
    : FileUrl(fileUrl), TagType((int)tagType), TagOffset((int)tagOffset), TagLength((int)tagLength), TagDataOffset((int)tagDataOffset)
{
}
}   // namespace ns_Scaleform_GFx_ProgressHandler_TagInfo_ctor

// @f4 0x1421f26a0
namespace ns_Scaleform_Array_dtor_GFx_MovieDef {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_GFx_MovieDef(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_Array_dtor_GFx_MovieDef

// @f4 0x1421f2750
namespace ns_Scaleform_ArrayBase_dtor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(void*, void*);

void Scaleform_ArrayBase_dtor_GFx_MovieDef(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_GFx_MovieDef

// @f4 0x1421f2780
namespace ns_Scaleform_ArrayBase_dtor_GFx_MovieDef_2 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_GFx_MovieDef_2(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_GFx_MovieDef_2

// @f4 0x1421f27f0
namespace ns_Scaleform_ArrayBase_dtor_GFx_MovieDef_3 {
class Allocator
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
inline Allocator& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx { class Resource { public: void Release(); }; } }

struct ArrayBase
{
    Scaleform::GFx::Resource** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase() throw();
};

// src: PC_PDB_2019 0x1421f27f0
ArrayBase::~ArrayBase() throw()
{
    Scaleform::GFx::Resource** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            (*p)->Release();
        p--;
    }
    GetAllocator().Free(Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_GFx_MovieDef_3

// @f4 0x1421f28b0
namespace ns_Scaleform_ArrayData_dtor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(void*, void*);

void Scaleform_ArrayData_dtor_GFx_MovieDef(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayData_dtor_GFx_MovieDef

// @f4 0x1421f28e0
namespace ns_Scaleform_ArrayData_dtor_GFx_MovieDef_2 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_GFx_MovieDef_2(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayData_dtor_GFx_MovieDef_2

// @f4 0x1421f2950
namespace ns_Scaleform_ArrayData_dtor_GFx_MovieDef_3 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
namespace GFx {
class Resource { public: void Release(); };
class MovieDefImpl : public Resource {};
}
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase() {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    ~ArrayData();
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1421f2950
template <>
ArrayData<Ptr<GFx::MovieDefImpl>, AllocatorLH<Ptr<GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::~ArrayData() {
}
}   // namespace ns_Scaleform_ArrayData_dtor_GFx_MovieDef_3

// @f4 0x1421f29f0
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct FrameLabelInfo
{
    void* allocation;
    uint8_t unknown008[0x10];
};

struct ArrayDataBase
{
    FrameLabelInfo* elements;
    uint64_t count;
};

struct AllocationHeader
{
    uint8_t unknown000[8];
    long refCount;
};

class VirtualObject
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_GFx_MovieDef(ArrayDataBase* object)
{
    uint64_t count = object->count;
    FrameLabelInfo* current = object->elements + (count - 1);
    if (count != 0)
    {
        do
        {
            void* header = (void*)((uint64_t)current->allocation & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&((AllocationHeader*)header)->refCount) == 0)
                Scaleform_Memory_pGlobalHeap->unknown060(header);
            --count;
            --current;
        } while (count != 0);
    }
    Scaleform_Memory_pGlobalHeap->unknown060(object->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef

// @f4 0x1421f2a70
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(void*, void*);

void Scaleform_ArrayDataBase_dtor_GFx_MovieDef_2(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef_2

// @f4 0x1421f2aa0
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef_3 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_GFx_MovieDef_3(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef_3

// @f4 0x1421f2b10
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef_4 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_ArrayDataBase_dtor_GFx_MovieDef_4(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_MovieDef_4

// @f4 0x1421f2ba0
namespace ns_Scaleform_ArrayLH_dtor_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(void*, void*);

void Scaleform_ArrayLH_dtor_GFx_MovieDef(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_GFx_MovieDef

// @f4 0x1421f2bd0
namespace ns_Scaleform_ArrayLH_dtor_GFx_MovieDef_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_ArrayLH_dtor_GFx_MovieDef_2(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_GFx_MovieDef_2

// @f4 0x1421f2c30
namespace ns_Scaleform_AutoPtr_dtor_GFx_MovieDef {
// src: reasoned name unknown; kept as the placeholder (AutoPtr<ArrayLH<MovieDataDef::SceneInfo>>'s destructor).
// Deletes the owned scene array (destroying its elements and freeing its buffer) and clears the pointer.

struct SceneInfo1421f2c30;

void Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(SceneInfo1421f2c30* data, size_t count);   // ConstructorMov<SceneInfo>::DestructArray

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform's global heap

struct SceneArray
{
    ~SceneArray()
    {
        Scaleform_ConstructorMov_DestructArray_Scaleform_GFx_MovieDataDef_SceneInfo_u_int64(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    SceneInfo1421f2c30* Data;
    size_t Size;
};

struct ScenesPtr
{
    void Scaleform_AutoPtr_dtor_GFx_MovieDef();

    SceneArray* pObject;
    bool Owner;
};

void ScenesPtr::Scaleform_AutoPtr_dtor_GFx_MovieDef()
{
    if (pObject)
    {
        if (Owner)
        {
            Owner = false;
            delete pObject;
        }
        pObject = 0;
    }
    Owner = false;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_GFx_MovieDef

// @f4 0x1421f2d90
namespace ns_Scaleform_HashSet_dtor_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f2d90
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1421f2d90
{
    Entry& E(unsigned __int64 index) { return ((Entry*)(pTable + 1))[index]; }
    ~HashSet_1421f2d90()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType* pTable;
};

void Scaleform_HashSet_dtor_GFx_MovieDef(HashSet_1421f2d90* p)
{
    p->~HashSet_1421f2d90();
}
}   // namespace ns_Scaleform_HashSet_dtor_GFx_MovieDef

// @f4 0x1421f2e50
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef {
namespace Scaleform {

class MemoryHeap
{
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

template <class C>
struct FixedSizeHash {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    ~HashSetBase();

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

// src: PC_PDB_2019 0x1421f2e50
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
HashSetBase<C, HashF, AltHashF, Allocator, Entry>::~HashSetBase()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}

template class HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>, HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >;

}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef

// @f4 0x1421f2eb0
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_2 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual __int64 Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern __int64 Scaleform_Memory_pGlobalHeap;

__int64 Scaleform_HashSetBase_dtor_GFx_MovieDef(__int64 obj)
{
    __int64 value;
    __int64 index;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    __int64 result = *(__int64*)obj;
    if (result != 0) {
        value = *(__int64*)((char*)result + 8);
        index = 0;
        count = value + 1;
        do {
            ptr = *(__int64*)obj;
            if (*(__int64*)((char*)ptr + index + 16) != -2) {
                ptr2 = *(__int64*)((char*)ptr + index + 40);
                if (ptr2 != 0) {
                    ((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x10) + 0x10))(ptr2 + 16);
                }
                *(__int64*)((char*)ptr + index + 16) = -2;
            }
            index += 32;
            --count;
        } while (count != 0);
        result = ((VObject*)Scaleform_Memory_pGlobalHeap)->Unk_0C(*(__int64*)obj);
        *(__int64*)obj = count;
    }
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_2

// @f4 0x1421f2f40
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_3 {
struct MemoryManager_1421f7e50;

class MemoryManager_1421f2f40 {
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

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint32_t handle;
    uint32_t unk24;
    void* object;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

class HandleManager;

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_dtor_GFx_MovieDef_2(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    Scaleform_GFx_Resource_Release(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager_1421f2f40*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_3

// @f4 0x1421f2fd0
namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_4 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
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

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f2fd0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_MovieDef_4

// @f4 0x1421f9170
namespace ns_Scaleform_HashsetCachedEntry_Free_GFx_MovieDef {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedEntry_Free_GFx_MovieDef(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_GFx_MovieDef

// @f4 0x1421f91b0
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef(uint64_t *argument1)
{
  int64_t value1;

  value1 = argument1[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = 0xfffffffffffffffe;
  return;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef

// @f4 0x1421f91e0
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 names a HashsetCachedNodeEntry<HashNode<String, bool, ...>>::Free here, but that layout keeps the
// string at +0x10 while this body frees one at +0x18 (a shared folded body), so the placeholder stays
void Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_2(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_2

// @f4 0x1421f9220
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_3 {
struct MemoryManager_1421f7e50;

struct MemoryManagerVtbl;

struct MemoryManager_1421f9220
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_1421f9220* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock* block;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_3(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<MemoryManager_1421f9220**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager_1421f9220**>(&Scaleform_Memory_pGlobalHeap)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_3

// @f4 0x1421f9260
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_4 {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_4(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_4

// @f4 0x1421f92a0
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_5 {
// void Scaleform::HashsetCachedNodeEntry<StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>, ...::NodeHashF>::Free()
// src: PC_PDB_2019 0x1421f92a0

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p) throw();
};


class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this); // Memory::pGlobalHeap
        }
    };
    union { DataDesc* pData; unsigned __int64 HeapTypeBits; };
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    ~String() { GetData()->Release(); }
};

namespace GFx {

class Resource
{
public:
    void Release() throw();
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    HandleType HType;
    Resource* pResource;
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
};

}

struct StringLH_HashNode_1421f92a0
{
    String First;
    GFx::ResourceHandle Second;
};

struct Entry
{
    __int64 NextInChain;
    unsigned __int64 HashValue;
    StringLH_HashNode_1421f92a0 Value;
    void Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_5();
};

void Entry::Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_5()
{
    Value.~StringLH_HashNode_1421f92a0();
    NextInChain = -2;
}

}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_GFx_MovieDef_5

// @f4 0x1421f92f0
namespace ns_Scaleform_HashsetNodeEntry_Free_GFx_MovieDef {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void Scaleform_GFx_Resource_Release(void* ptr);

void Scaleform_HashsetNodeEntry_Free_GFx_MovieDef(RefCounted* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            Scaleform_GFx_Resource_Release(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_GFx_MovieDef

// @f4 0x1421f9340
namespace ns_Scaleform_Hash_Get_Scaleform_Render_ShapeMeshProvider {
struct BSTArrayData
{
    void* data;
    uint32_t capacity;
};

struct Container
{
    BSTArrayData array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider(Container* container);

void* Scaleform_Hash_Get_Scaleform_Render_ShapeMeshProvider(Container* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_ShapeMeshProvider(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_Scaleform_Render_ShapeMeshProvider

// @f4 0x1421f9380
namespace ns_Scaleform_Hash_Get_Scaleform_GFx_ResourceId {
struct BSTArrayData
{
    void* data;
    uint32_t capacity;
};

struct Container
{
    BSTArrayData array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId(Container* container);

void* Scaleform_Hash_Get_Scaleform_GFx_ResourceId(Container* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ResourceId(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_Scaleform_GFx_ResourceId

// @f4 0x1421f93c0
namespace ns_Scaleform_GFx_StateBag_GetAS2Support {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

uint64_t * Scaleform_GFx_StateBag_GetAS2Support(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*argument1 + 0x18)))((uint64_t)(argument1), (uint64_t)(0x26));
  *argument2 = value1;
  return argument2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetAS2Support

// @f4 0x1421f93e0
namespace ns_Scaleform_GFx_StateBag_GetAS3Support {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetAS3Support(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x27);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetAS3Support

// @f4 0x1421f94a0
namespace ns_Scaleform_GFx_MovieDefImpl_GetBindDataHeap {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_GFx_MovieDefImpl_GetBindDataHeap(Object* apArg1)
{
    return apArg1->m38->m10;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetBindDataHeap

// @f4 0x1421f94b0
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindState {
// src: PC_PDB_2019 0x1421f94b0

namespace Scaleform
{
    namespace GFx
    {
        class MovieDefImpl
        {
        public:
            // The background binding task of a movie definition; only the bind state is read here.
            class BindTaskData
            {
            public:
                unsigned int GetBindState() const;

            private:
                uint8_t m_reserved[0xe0];
                volatile unsigned int BindState;
            };
        };

        // src: PC_PDB_2019 0x1421f94b0
        unsigned int MovieDefImpl::BindTaskData::GetBindState() const
        {
            return BindState;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindState

// @f4 0x1421f94c0
namespace ns_Scaleform_GFx_MovieBindProcess_GetBindState {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int Scaleform_GFx_MovieBindProcess_GetBindState(Object* apArg1)
{
    return apArg1->m38->me0;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetBindState

// @f4 0x1421f94d0
namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateFlags {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int Scaleform_GFx_MovieBindProcess_GetBindStateFlags(Object* apArg1)
{
    return apArg1->m38->me0 & 0xfffffff0;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateFlags

// @f4 0x1421f94e0
namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateType {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int Scaleform_GFx_MovieBindProcess_GetBindStateType(Object* apArg1)
{
    return apArg1->m38->me0 & 0xf;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateType

// @f4 0x1421f94f0
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindUpdateSync {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8; // +0xe8
};


void* Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindUpdateSync(Object* apArg1)
{
    return apArg1->me8;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindUpdateSync

// @f4 0x1421f9500
namespace ns_Scaleform_GFx_CharacterDef_GetBoundsLocal {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_CharacterDef_GetBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_GetBoundsLocal

// @f4 0x1421f9510
namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef

// @f4 0x1421f9520
namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef_2()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_GFx_MovieDef_2

// @f4 0x1421f9530
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef

// @f4 0x1421f9540
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_2()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_2

// @f4 0x1421f9550
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_3 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_3()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_3

// @f4 0x1421f9560
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_4 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_4();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_4()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_4

// @f4 0x1421f9570
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_5 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_5();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_5()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_GFx_MovieDef_5

// @f4 0x1421f9580
namespace ns_Scaleform_HashsetNodeEntry_GetCachedHash_GFx_MovieDef {
struct UnkObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;
};

uint64_t Scaleform_HashsetNodeEntry_GetCachedHash_GFx_MovieDef(UnkObject* obj, uint64_t mask)
{
    uint32_t value = obj->value;
    return ((uint64_t)value >> 8 ^ value) & mask;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_GetCachedHash_GFx_MovieDef

// @f4 0x1421f95a0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef

// @f4 0x1421f95b0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_2 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_2: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_2(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_2

// @f4 0x1421f95c0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_3 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_3: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_3(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_3

// @f4 0x1421f95d0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_4 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_4: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_4(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_4

// @f4 0x1421f95e0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_5 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_5: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_5(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_5

// @f4 0x1421f95f0
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_6 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_6: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_6(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_6

// @f4 0x1421f9600
namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_7 {
// Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_7: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_7(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_GFx_MovieDef_7

// @f4 0x1421f9610
namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_Scaleform_String_u_int {
// Scaleform::StringHashLH<unsigned int,2,String::NoCaseHashFunctor,...>::GetCaseInsensitive
// src: PC_PDB_2019 0x1421f9610
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    unsigned __int64 GetSize() const { return GetData()->GetSize(); }
    static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String& key) : pStr(&key) {}
    };
};

struct Node
{
    String First;
    unsigned int Second;
};

struct Entry
{
    __int64 NextInChain;
    unsigned __int64 HashValue;
    Node Value;
};

struct TableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    Entry Entries[1];
};

struct HashSet
{
    TableType* pTable;

    __int64 Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2(const String::NoCaseKey& key, unsigned __int64 hashValue) const; // findIndexCore<NoCaseKey>

    __int64 findIndexAlt(const String::NoCaseKey& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 h = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize());
        unsigned __int64 mask = pTable->SizeMask;
        unsigned __int64 hashValue = mask & h;
        return Scaleform_HashSetBase_findIndexCore_GFx_MovieDef_2(key, hashValue);
    }
    const Node* GetAlt(const String::NoCaseKey& key) const
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};

struct StringHash
{
    HashSet mHash;

    bool Scaleform_StringHashLH_GetCaseInsensitive(const String& key, unsigned int* pvalue) const
    {
        String::NoCaseKey ikey(key);
        const Node* p = mHash.GetAlt(ikey);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
};

bool (StringHash::*keep)(const String&, unsigned int*) const = &StringHash::Scaleform_StringHashLH_GetCaseInsensitive;

}
}   // namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_Scaleform_String_u_int

// @f4 0x1421f96a0
namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle {
namespace Scaleform {

namespace GFx {
class Resource { public: void AddRef(); void Release(); };
class ResourceHandle
{
public:
    enum HandleType { RH_Pointer = 0, RH_Index = 1 };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union { unsigned BindIndex; Resource* pResource; };
};
}

class String
{
public:
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };
    struct DataDesc
    {
        uint64_t GetSize() const { return Size & 0x7fffffffffffffffULL; }
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    struct NoCaseHashFunctor
    {
        uint64_t operator()(const String& data) const
        {
            uint64_t size = data.GetSize();
            return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
        }
    };
    struct NoCaseKey { const String* pStr; };
    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed = 5381);
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(uint64_t)HT_Mask); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
};

class StringLH : public String {};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const String::NoCaseKey& key) const
        {
            uint64_t size = key.pStr->GetSize();
            return String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
        }
    };
    StringLH First;
    C Second;
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    struct EntryRef { int64_t NextInChain; uint64_t HashValue; C Value; };
    template <class K>
    const C* GetAlt(const K& key) const
    {
        int64_t index = findIndexAlt(key);
        if (index >= 0)
            return &((const EntryRef*)((const char*)pTable + 0x10))[index].Value;
        return 0;
    }

private:
    template <class K>
    int64_t findIndexAlt(const K& key) const;
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
int64_t HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (!pTable)
        return -1;
    uint64_t size = key.pStr->GetSize();
    uint64_t hashValue = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
    return findIndexCore(key, hashValue & pTable->SizeMask);
}

template <class C, int Id, class HashF, class Node, class Entry>
class StringHashLH
{
public:
    bool GetCaseInsensitive(const String& key, GFx::ResourceHandle* pvalue) const;
    HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<C, Id>, Entry> mHash;
};

template <class C, int Id, class HashF, class Node, class Entry>
bool StringHashLH<C, Id, HashF, Node, Entry>::GetCaseInsensitive(const String& key, GFx::ResourceHandle* pvalue) const
{
    String::NoCaseKey ikey = { &key };
    const Node* p = mHash.GetAlt(ikey);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> Node;
// src: PC_PDB_2019 0x1421f96a0
template bool StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, Node, HashsetCachedNodeEntry<Node, Node::NodeHashF> >::GetCaseInsensitive(const String&, GFx::ResourceHandle*) const;

}
}   // namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_Scaleform_String_Scaleform_GFx_ResourceHandle

// @f4 0x1421f9bd0
namespace ns_Scaleform_GFx_MovieDefImpl_GetExportedResourceIdByName {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f9bd0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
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
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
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
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    bool        operator == (const String& str) const
    {
        return (SFstrcmp(GetData()->Data, str.GetData()->Data)== 0);
    }
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    typedef typename Container::Iterator        Iterator;
    inline Iterator        Begin()              { return mHash.Begin(); }
    inline Iterator        End()                { return mHash.End(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId()                              { Id = InvalidId; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDefImpl;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
    public:
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
    Ptr<LoadTaskData>  pData;
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    ResourceId              GetExportedResourceIdByName(const String& name) const;
};
}}
namespace Scaleform { namespace GFx {
ResourceId MovieDefImpl::GetExportedResourceIdByName(const String& name) const
{
    typedef HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> > THASH;
    MovieDataDef::LoadTaskData::ResourceLocker lock(GetDataDef()->pData);
    THASH::ConstIterator it = GetDataDef()->pData->InvExports.Begin();
    for(; it != GetDataDef()->pData->InvExports.End(); ++it)
    {
        if (it->Second == name)
            return it->First;
    }
    return ResourceId();
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetExportedResourceIdByName

// @f4 0x1421f9d70
namespace ns_Scaleform_GFx_MovieDefImpl_GetExporterInfo {
int * Scaleform_GFx_MovieDefImpl_GetExporterInfo(int64_t argument1)
{
  int *value1;

  value1 = (int *)(*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x18) + 0x40) + 0x80)
  ;
  if (*value1 == 0) {
    value1 = (int *)0x0;
  }
  return value1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetExporterInfo

// @f4 0x1421f9d90
namespace ns_Scaleform_GFx_MovieDefImpl_GetFileAttributesA {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


int Scaleform_GFx_MovieDefImpl_GetFileAttributesA(Object* apArg1)
{
    return apArg1->m38->m18->m40->md0;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFileAttributesA

// @f4 0x1421f9db0
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetFileURL {
// src: PC_PDB_2019 0x1421f9db0

namespace Scaleform
{
namespace GFx
{

// The key's stored file data: the URL is kept as a tagged offset at +0x10,
// whose low two bits are flags.
struct MovieDataFileKeyData
{
    unsigned char m_reserved00[0x10];
    uintptr_t     m_urlOffset;   // 0x10
};

// Inherits its vtable from ResourceKey::KeyInterface.
class GFxMovieDataDefFileKeyInterface
{
public:
    virtual const char* GetFileURL(void* hdata) const;
};

const char* GFxMovieDataDefFileKeyInterface::GetFileURL(void* hdata) const
{
    const MovieDataFileKeyData* pData = (const MovieDataFileKeyData*)hdata;
    return (const char*)((pData->m_urlOffset & ~(uintptr_t)3) + 0xc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetFileURL

// @f4 0x1421f9dc0
namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL();
};

int BGSActionData::Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL

// @f4 0x1421f9dd0
namespace ns_Scaleform_GFx_MovieDefImpl_GetFileURL {
// src: PC_PDB_2019 0x1421f9dd0

namespace Scaleform
{
namespace GFx
{
class MovieDefImpl
{
public:
    virtual const char* GetFileURL() const;
};
}
}

// The URL is a string handle reached through the movie's file objects; the
// character data starts after the handle's header. The class layout is not part
// of the shared headers.
const char* Scaleform::GFx::MovieDefImpl::GetFileURL() const
{
    unsigned long long handle = *(const unsigned long long*)((const char*)this + 0x38);
    handle = *(const unsigned long long*)((const char*)handle + 0x18);
    handle = *(const unsigned long long*)((const char*)handle + 0x40);
    handle = *(const unsigned long long*)((const char*)handle + 0x48);
    return (const char*)(handle & ~(unsigned long long)3) + 0xc;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFileURL

// @f4 0x1421f9df0
namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetFillStyle {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ConstShapeNoStyles_GetFillStyle() {
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetFillStyle

// @f4 0x1421f9e00
namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount();
};

int BGSActionData::Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount

// @f4 0x1421f9e10
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFont {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


void* Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFont(Object* apArg1)
{
    return apArg1->m120;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFont

// @f4 0x1421f9e20
namespace ns_Scaleform_GFx_MovieDataDef_GetFirstFont {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


void* Scaleform_GFx_MovieDataDef_GetFirstFont(Object* apArg1)
{
    return apArg1->m40->m120;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFirstFont

// @f4 0x1421f9e30
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFrameBindData {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};


void* Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFrameBindData(Object* apArg1)
{
    return apArg1->m100;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFrameBindData

// @f4 0x1421f9e40
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstImport {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstImport(Object* apArg1)
{
    return apArg1->m110;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstImport

// @f4 0x1421f9e50
namespace ns_Scaleform_GFx_MovieDataDef_GetFirstImport {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* Scaleform_GFx_MovieDataDef_GetFirstImport(Object* apArg1)
{
    return apArg1->m40->m110;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFirstImport

// @f4 0x1421f9e60
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_GetFlags {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x72];
    unsigned short m72; // +0x72
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* Scaleform_GFx_GFxPlaceObjectUnpacked_GetFlags(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m72;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_GetFlags

// @f4 0x1421f9e70
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFontData {
// src: PC_PDB_2019 0x1421f9e70
namespace Scaleform {
namespace Render { struct Font { char unk00[56]; }; }
namespace GFx { struct ResourceId { volatile unsigned long Id; }; }
}
struct FontNode {
    unsigned long Id;
    unsigned int unk04;
    Scaleform::Render::Font* pFont;
    void* unk10;
    FontNode* pNext;
};
struct LoadTaskDataStandIn { char unk00[0x120]; FontNode* pResources; };
Scaleform::Render::Font* Scaleform_GFx_MovieDataDef_LoadTaskData_GetFontData(LoadTaskDataStandIn* pThis, const Scaleform::GFx::ResourceId* __restrict rid)
{
    FontNode* p = pThis->pResources;
    while (p) {
        if (p->Id == rid->Id)
            return p->pFont;
        p = p->pNext;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFontData

// @f4 0x1421f9ea0
namespace ns_Scaleform_GFx_LoadStates_GetFontPackParams {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_GFx_LoadStates_GetFontPackParams(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace ns_Scaleform_GFx_LoadStates_GetFontPackParams

// @f4 0x1421fa3f0
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameCount {
namespace Scaleform {

template <class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace GFx {

class MovieDataDef
{
public:
    // Load-time data shared by the movie definition; only the frame count is used here.
    class LoadTaskData
    {
    public:
        char         Unknown00[0x74];
        unsigned int FrameCount;     // offset 0x74
    };

    virtual ~MovieDataDef();
    virtual unsigned int GetFrameCount() const;

    char              Unknown08[0x38];
    Ptr<LoadTaskData> pData;         // offset 0x40
};

// src: PC_PDB_2019 0x1421fa3f0
// The frame count is read from the shared load data.
unsigned int MovieDataDef::GetFrameCount() const
{
    return pData->FrameCount;
}

} }
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameCount

// @f4 0x1421fa400
namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameCount {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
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
    virtual void vf10();
};


void Scaleform_GFx_MovieDefImpl_GetFrameCount(Object* apArg1)
{
    apArg1->m38->m18->vf10();
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameCount

// @f4 0x1421fa4a0
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabel {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabel(void*);

void Scaleform_GFx_MovieDataDef_GetFrameLabel(Object* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabel(apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabel

// @f4 0x1421fa640
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabels {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabels(void*);

void Scaleform_GFx_MovieDataDef_GetFrameLabels(Object* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabels(apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabels

// @f4 0x1421fa650
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRate {
struct Inner
{
    uint8_t unk00[0x70];
    float value;
};

struct Outer
{
    uint8_t unk00[0x40];
    Inner* inner;
};

float Scaleform_GFx_MovieDataDef_GetFrameRate(Outer* obj)
{
    return obj->inner->value;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRate

// @f4 0x1421fa660
namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FrameRateSource
{
    uint8_t unknown000[0x70];
    float frameRate;
};

struct MovieDefData
{
    uint8_t unknown000[0x40];
    FrameRateSource* source;
};

struct FrameRateHolder
{
    uint8_t unknown000[0x18];
    MovieDefData* data;
};

struct MovieDefImpl
{
    uint8_t unknown000[0x38];
    FrameRateHolder* holder;
};

float Scaleform_GFx_MovieDefImpl_GetFrameRate(const MovieDefImpl* object)
{
    FrameRateHolder* holder = object->holder;
    MovieDefData* data = holder->data;
    FrameRateSource* source = data->source;
    return source->frameRate;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRate

// @f4 0x1421fa680
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRect {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int8_t pad0[0x40];
    Object2* m40; // +0x40
    Object3* Scaleform_GFx_MovieDataDef_GetFrameRect(Object3* __restrict apArg2);
};

struct Object2
{
    char pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
};

struct Object3
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};


Object3* Object::Scaleform_GFx_MovieDataDef_GetFrameRect(Object3* __restrict apArg2)
{
    Object2* __restrict value = this->m40;
    apArg2->m0 = this->m40->m60 * 0.05f;
    float value3 = value->m64;
    apArg2->m4 = 0.05f * value3;
    apArg2->m8 = (this->m40->m68 * 0.05f);
    auto t1 = value->m6c;
    apArg2->mc = t1 * 0.05f;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRect

// @f4 0x1421fa6d0
namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRect {
// virtual Scaleform::Render::Rect<float> Scaleform::GFx::MovieDefImpl::GetFrameRect() const
// src: PC_PDB_2019 0x1421fa6d0
namespace Scaleform {
namespace Render {
template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}
};
}
namespace GFx {

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline Render::Rect<float> TwipsToPixels(const Render::Rect<float>& r)
{
    return Render::Rect<float>(TwipsToPixels(r.x1), TwipsToPixels(r.y1), TwipsToPixels(r.x2), TwipsToPixels(r.y2));
}

class MovieDataDef
{
public:
    char pad[0x60];
    Render::Rect<float> FrameRect;
};

class MovieDataDefHolder
{
public:
    char pad[0x40];
    MovieDataDef* pData;
    const Render::Rect<float>& GetFrameRect() const { return pData->FrameRect; }
};

class BindData
{
public:
    char pad[0x18];
    MovieDataDefHolder* pDataDef;
};

class MovieDefImpl
{
public:
    virtual Render::Rect<float> GetFrameRect() const;
    char pad[0x30];
    BindData* pBindData;
};

// src: PC_PDB_2019 0x1421fa6d0
Render::Rect<float> MovieDefImpl::GetFrameRect() const
{
    return TwipsToPixels(pBindData->pDataDef->GetFrameRect());
}

}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRect

// @f4 0x1421fa720
namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef {
int64_t Scaleform_HashNode_GetHash_GFx_MovieDef(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef

// @f4 0x1421fa750
namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef_2 {
uint64_t Scaleform_HashNode_GetHash_GFx_MovieDef_2(uint32_t* value)
{
    uint32_t v = *value;
    return (uint64_t)v ^ ((uint64_t)v >> 8);
}
}   // namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef_2

// @f4 0x1421fa760
namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef_3 {
int64_t Scaleform_HashNode_GetHash_GFx_MovieDef_3(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef_3

// @f4 0x1421fa790
namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef_4 {
// src: PC_PDB_2019 0x1421fa790
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashNode_GetHash_GFx_MovieDef_4

// @f4 0x1421fa7c0
namespace ns_Scaleform_StringLH_HashNode_GetHash_GFx_MovieDef {
// src: PC_PDB_2019 0x1421fa7c0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_GetHash_GFx_MovieDef

// @f4 0x1421fa7f0
namespace ns_Scaleform_StringLH_HashNode_GetHash_GFx_MovieDef_2 {
// src: PC_PDB_2019 0x1421fa7f0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_GetHash_GFx_MovieDef_2

// @f4 0x1421fa820
namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef {
namespace Scaleform {
namespace GFx {
struct ResourceId {
    uint8_t data[8];
};
}
struct StringLH;
template<class T> struct FixedSizeHash;
template<class A, class B, class C> struct HashNode {
    struct NodeRef {
        const A* pFirst;
        const B* pSecond;
        unsigned __int64 GetHash() const;
    };
};
}

unsigned __int64 Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeRef::GetHash() const
{
    int64_t index;
    uint64_t hash;
    index = 8;
    hash = 0x1505u;
    do {
        --index;
        hash = 0x1003f * hash + (((const uint8_t*)pFirst)[index]);
    } while (index);
    return hash;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef

// @f4 0x1421fa850
namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_2 {
uint64_t Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef(uint32_t** handle)
{
    uint32_t value = **handle;
    return (value >> 8) ^ value;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_2

// @f4 0x1421fa860
namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_3 {
struct StringStub
{
    const char* m_data;
};

// djb2-style hash over the four bytes of a string field (multiplier 0x1003f, seed 0x1505).
unsigned __int64 Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_2(const StringStub& str)
{
    unsigned __int64 length = 4;
    unsigned __int64 hash = 0x1505;
    const char* data = str.m_data;
    do
    {
        --length;
        unsigned char ch = data[length];
        hash = hash * 0x1003f + ch;
    } while (length);
    return hash;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_3

// @f4 0x1421fa890
namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_4 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long             SInt32;

    class String
    {
    public:
        // Set when GetLength() == GetSize() for this string.
        static const UPInt Flag_LengthIsSize = (UPInt)1 << (sizeof(UPInt) * 8 - 1);

        enum HeapType
        {
            HT_Global  = 0,
            HT_Local   = 1,
            HT_Dynamic = 2,
            HT_Mask    = 3
        };

        struct DataDesc
        {
            UPInt           Size;
            volatile SInt32 RefCount;
            char            Data[1];

            UPInt GetSize() const { return Size & ~(UPInt)String::Flag_LengthIsSize; }
        };

        // The heap type of the string lives in the low bits of the data pointer.
        union
        {
            DataDesc* pData;
            UPInt     HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                UPInt     HeapTypeBits;
            } desc;

            desc.pData = pData;
            desc.HeapTypeBits &= ~(UPInt)HT_Mask;
            return desc.pData;
        }

        const char* ToCStr() const  { return GetData()->Data; }
        UPInt       GetSize() const { return GetData()->GetSize(); }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data.ToCStr(), size);
            }
        };
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        typedef HashNode<C, U, HashF> SelfType;

        C First;
        U Second;

        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

            // src: PC_PDB_2019 0x1421fa890
            UPInt GetHash() const { return HashF()(*pFirst); }
        };
    };

    template struct HashNode<String, bool, String::NoCaseHashFunctor>::NodeRef;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_GFx_MovieDef_4

// @f4 0x1421fa8c0
namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef {
struct StringData {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct TaggedString {
    volatile int64_t tagged;
    TaggedString(const TaggedString& rhs_) { tagged = rhs_.tagged; }
    TaggedString() {}
};

struct StringHolder {
    TaggedString* value;
    uint64_t Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef();
    __forceinline StringHolder& operator=(const StringHolder& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder::Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef()
{
    TaggedString* tagged;
    tagged = (&this->value)[0];
    union { StringData* data; unsigned char pad_1[8]; }; data = (StringData*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(Scaleform_String_BernsteinHashFunctionCIS((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef

// @f4 0x1421fa8f0
namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef_2 {
struct StringData {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct TaggedString {
    volatile int64_t tagged;
    TaggedString(const TaggedString& rhs_) { tagged = rhs_.tagged; }
    TaggedString() {}
};

struct StringHolder {
    TaggedString* value;
    uint64_t Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef_2();
    __forceinline StringHolder& operator=(const StringHolder& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder::Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef_2()
{
    TaggedString* tagged;
    tagged = (&this->value)[0];
    union { StringData* data; unsigned char pad_1[8]; }; data = (StringData*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(Scaleform_String_BernsteinHashFunctionCIS((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx_MovieDef_2

// @f4 0x1421fa920
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_GetHashCode {
struct HashState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t dataPtr;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint32_t seed);

uint64_t Scaleform_GFx_GFxMovieDataDefFileKeyData_GetHashCode(HashState* state)
{
    uint64_t ptr = state->dataPtr & ~(uint64_t)3;
    uint64_t length = *(uint64_t*)ptr & 0x7fffffffffffffffULL;
    uint64_t hash = Scaleform_String_BernsteinHashFunction((const void*)(ptr + 0xc), length, 0x1505);

    uint64_t h = state->unk18;
    h ^= state->unk28;
    h >>= 7;
    h ^= state->unk20;
    h ^= state->unk18;
    h ^= state->unk28;
    h ^= hash;
    return h;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_GetHashCode

// @f4 0x1421fa980
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetHashCode {
struct HashSource
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint32_t seed);

uint64_t Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetHashCode(void* unused, HashSource* source)
{
    uint64_t* block = (uint64_t*)(source->unk10 & 0xfffffffffffffffcULL);
    uint64_t length = *block & 0x7fffffffffffffffULL;
    const void* data = (const uint8_t*)block + 0xc;

    uint64_t hash = Scaleform_String_BernsteinHashFunction(data, length, 0x1505);

    uint64_t result = source->unk18 ^ source->unk28;
    result >>= 7;
    result ^= source->unk20;
    result ^= source->unk18;
    result ^= source->unk28;
    result ^= hash;
    return result;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetHashCode

// @f4 0x1421fa9e0
namespace ns_Scaleform_GFx_GFxMovieDefImplKey_GetHashCode {
uint64_t Scaleform_GFx_GFxMovieDefImplKey_GetHashCode(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x18);
  return *(uint64_t *)(argument1 + 0x10) ^
         ((*(uint64_t *)(argument1 + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKey_GetHashCode

// @f4 0x1421faa50
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_GetHashCode {
uint64_t Scaleform_GFx_GFxMovieDefImplKeyInterface_GetHashCode(uint64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x18);
  return *(uint64_t *)(argument2 + 0x10) ^
         ((*(uint64_t *)(argument2 + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_GetHashCode

// @f4 0x1421fab30
namespace ns_Scaleform_GFx_MovieDefImpl_GetHeight {
struct Inner
{
    char pad00[0x64];
    float low;
    char pad68[4];
    float high;
};

struct Middle
{
    char pad00[0x40];
    Inner* inner;
};

struct Outer
{
    char pad00[0x18];
    Middle* middle;
};

struct Root
{
    char pad00[0x38];
    Outer* outer;
};

extern float real_3d4ccccd;

float Scaleform_GFx_MovieDefImpl_GetHeight(Root* root)
{
    Inner* inner = root->outer->middle->inner;
    return ceilf((inner->high - inner->low) * real_3d4ccccd);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetHeight

// @f4 0x1421fab60
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId;
        void* Arena;
        HeapDesc() { Arena=0; Flags=4; MinAlign=32; Granularity=4096; Reserve=0; Threshold=~size_t(0); Limit=0; HeapId=5; }
    };
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Release();
};
namespace GFx { class MovieDataDef { public: class LoadTaskData {
    char loadState[0x38];
    MemoryHeap* pHeap;
    MemoryHeap* pImageHeap;
public:
    MemoryHeap* GetImageHeap();
}; };
// src: PC_PDB_2019 0x1421fab60
MemoryHeap* MovieDataDef::LoadTaskData::GetImageHeap() {
    if (!pImageHeap) {
        MemoryHeap::HeapDesc desc;
        MemoryHeap* heap = pHeap->CreateHeap("_Images", desc);
        if (pImageHeap) pImageHeap->Release();
        pImageHeap = heap;
    }
    return pImageHeap;
}
} }
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap

// @f4 0x1421fac00
namespace ns_Scaleform_GFx_MovieDefImpl_GetImageHeap {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap(void*);

void Scaleform_GFx_MovieDefImpl_GetImageHeap(Object* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap(apArg1->m38->m18->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetImageHeap

// @f4 0x1421fac20
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetImportSourceMovie {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::BindTaskData::GetImportSourceMovie
// src: PC_PDB_2019 0x1421fac20
struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH {
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetImportSourceMovie(unsigned importIndex);
    private:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
};

MovieDefImpl* MovieDefImpl::BindTaskData::GetImportSourceMovie(unsigned importIndex)
{
    Lock::Locker loc(&ImportSourceLock);
    if (importIndex >= ImportSourceMovies.GetSize())
        return 0;
    return ImportSourceMovies[importIndex];
}

}

}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetImportSourceMovie

// @f4 0x1421fac80
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace GFx
{
class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        unsigned int GetInitActionListSize() const;

        unsigned char m_pad_0000[0x190];                    // +0x000
        mutable CRITICAL_SECTION m_Lock;                    // +0x190
        unsigned char m_pad_01B8[0x1D8 - 0x1B8];            // +0x1B8
        unsigned int m_uiInitActionListSize;                // +0x1D8
    };
};
}
}

// src: PC_PDB_2019 0x1421fac80
unsigned int Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActionListSize() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return m_uiInitActionListSize;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize

// @f4 0x1421facc0
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions {
#define WIN32_LEAN_AND_MEAN

namespace Scaleform {
    struct Lock {
        CRITICAL_SECTION cs;

        struct Locker {
            Locker(Lock* lock) throw() : pLock(lock) {
                EnterCriticalSection(&pLock->cs);
            }
            ~Locker() throw() {
                LeaveCriticalSection(&pLock->cs);
            }
            Lock* pLock;
        };
    };

    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayLH {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Capacity;
    };

    namespace GFx {
        class ExecuteTag;

        struct TimelineDef {
            struct Frame {
                Frame& operator=(const Frame& rhs) {
                    pTagPtrList = rhs.pTagPtrList;
                    TagCount = rhs.TagCount;
                    return *this;
                }
                ExecuteTag** pTagPtrList;
                unsigned int TagCount;
            };
        };

        class MovieDataDef {
        public:
            class LoadTaskData {
            public:
                bool GetInitActions(TimelineDef::Frame* pframe, int frameNumber) const;

                uint8_t pad0[400];
                mutable Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> Playlist;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> InitActionList;
            };
        };
    }
}

// src: PC_PDB_2019 0x1421facc0
bool Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActions(
    TimelineDef::Frame* pframe,
    int frameNumber) const
{
    Lock::Locker lock(&PlaylistLock);
    if (static_cast<unsigned int>(frameNumber) >= InitActionList.Size) {
        return false;
    }
    *pframe = InitActionList.Data[frameNumber];
    return true;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x1421fad40
namespace ns_Scaleform_GFx_MovieDataDef_GetInitActions {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions(void*);

void Scaleform_GFx_MovieDataDef_GetInitActions(Object* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions(apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetInitActions

// @f4 0x1421fad50
namespace ns_Scaleform_GFx_MovieDataDef_GetKey {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey(void*, void*);

void* Scaleform_GFx_MovieDataDef_GetKey(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey(apArg2, &apArg1->m28);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetKey

// @f4 0x1421fad70
namespace ns_Scaleform_GFx_MovieDefImpl_GetKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_GFx_MovieDefImpl_CreateMovieKey(void*, void*, void*);

void* Scaleform_GFx_MovieDefImpl_GetKey(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_MovieDefImpl_CreateMovieKey(apArg2, apArg1->m38->m18, apArg1->m30);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetKey

// @f4 0x1421fadc0
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetKeyType {
// src: PC_PDB_2019 0x1421fadc0

namespace Scaleform {
namespace GFx {
namespace ResourceKey {

enum KeyType {
    KEY_TYPE_2 = 2
};

} // namespace ResourceKey

class GFxMovieDefImplKeyInterface {
public:
    virtual ResourceKey::KeyType GetKeyType(void* hdata) const;
};

ResourceKey::KeyType GFxMovieDefImplKeyInterface::GetKeyType(void* hdata) const {
    return ResourceKey::KEY_TYPE_2;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetKeyType

// @f4 0x1421fadd0
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_GetKeyType {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_GFxMovieDefImplKeyInterface_GetKeyType()
{
    return 1;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_GetKeyType

// @f4 0x1421fae70
namespace ns_Scaleform_GFx_MovieDataDef_GetLabeledFrame {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetLabeledFrame(void*);

void Scaleform_GFx_MovieDataDef_GetLabeledFrame(Object* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetLabeledFrame(apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetLabeledFrame

// @f4 0x1421fae80
namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadDataHeap {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_GFx_MovieDefImpl_GetLoadDataHeap(Object* apArg1)
{
    return apArg1->m38->m18->m40->m38;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadDataHeap

// @f4 0x1421faea0
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetLoadingFrame {
namespace Scaleform
{
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    namespace GFx
    {
        class MovieDataDef;
        class LoadUpdateSync;

        class ResourceBinding
        {
        public:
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
        };

        class MovieDefImpl
        {
        public:
            class BindTaskData : public RefCountImplCore
            {
            public:
                unsigned GetLoadingFrame() const;

                MemoryHeap*                      pHeap;
                Ptr<MovieDataDef>                pDataDef;
                MovieDefImpl*                    pDefImpl_Unsafe;
                unsigned                         LoadFlags;
                ResourceBinding                  ResourceBinding;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ImportSourceMovies;
                Lock                             ImportSourceLock;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ResourceImports;
                void*                            BoundShapeMeshProviders;
                volatile unsigned                BindState;
                Ptr<LoadUpdateSync>              pBindUpdate;
                volatile unsigned                BindingFrame;
                volatile unsigned long           BytesLoaded;
                volatile bool                    BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421faea0
        unsigned MovieDefImpl::BindTaskData::GetLoadingFrame() const
        {
            return BindingFrame;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetLoadingFrame

// @f4 0x1421faeb0
namespace ns_Scaleform_GFx_MovieDataDef_GetLoadingFrame {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xe8];
    int me8; // +0xe8
};


int Scaleform_GFx_MovieDataDef_GetLoadingFrame(Object* apArg1)
{
    return apArg1->m40->me8;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetLoadingFrame

// @f4 0x1421faec0
namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadingFrame {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xf0];
    int mf0; // +0xf0
};


int Scaleform_GFx_MovieDefImpl_GetLoadingFrame(Object* apArg1)
{
    return apArg1->m38->mf0;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadingFrame

// @f4 0x1421faed0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetMetadata {
uint32_t Scaleform_GFx_MovieDataDef_LoadTaskData_GetMetadata(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  uint32_t value1;

  if (argument2 == 0) {
    return *(uint32_t *)(argument1 + 0xe0);
  }
  value1 = *(uint32_t *)(argument1 + 0xe0);
  if (argument3 < *(uint32_t *)(argument1 + 0xe0)) {
    value1 = argument3;
  }
  if (*(int64_t *)(argument1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(argument1 + 0xd8)), (size_t)(value1));
  }
  return value1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetMetadata

// @f4 0x1421faf20
namespace ns_Scaleform_GFx_MovieDataDef_GetMetadata {
uint32_t Scaleform_GFx_MovieDataDef_GetMetadata(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(argument1 + 0x40);
  if (argument2 == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (argument3 < *(uint32_t *)(value1 + 0xe0)) {
    value2 = argument3;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetMetadata

// @f4 0x1421faf70
namespace ns_Scaleform_GFx_MovieDefImpl_GetMetadata {
uint32_t Scaleform_GFx_MovieDefImpl_GetMetadata(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x18) + 0x40);
  if (argument2 == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (argument3 < *(uint32_t *)(value1 + 0xe0)) {
    value2 = argument3;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetMetadata

// @f4 0x1421fafd0
namespace ns_Scaleform_GFx_MovieDefImpl_GetMovieDataResource {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* Scaleform_GFx_MovieDefImpl_GetMovieDataResource(Object* apArg1)
{
    return apArg1->m38->m18;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetMovieDataResource

// @f4 0x1421fc020
namespace ns_Scaleform_AtomicOps_unsigned_int_Load_Acquire {
// Scaleform_AtomicOps_unsigned_int_Load_Acquire: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_AtomicOps_unsigned_int_Load_Acquire(int* self)
{
    return *self;
}
}   // namespace ns_Scaleform_AtomicOps_unsigned_int_Load_Acquire

// @f4 0x1421fc030
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_FontDataUseNode_Load_Acquire {
struct Obj
{
    void* f;
};

void* Scaleform_AtomicOps_Scaleform_GFx_FontDataUseNode_Load_Acquire(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_FontDataUseNode_Load_Acquire

// @f4 0x1421fc040
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_FrameBindData_Load_Acquire {
struct Obj
{
    void* f;
};

void* Scaleform_AtomicOps_Scaleform_GFx_FrameBindData_Load_Acquire(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_FrameBindData_Load_Acquire

// @f4 0x1421fc050
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire();
};

void* Obj::Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ResourceDataNode_Load_Acquire

// @f4 0x1421fc060
namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ImportData_Load_Acquire {
struct Obj
{
    void* f;
};

void* Scaleform_AtomicOps_Scaleform_GFx_ImportData_Load_Acquire(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_AtomicOps_Scaleform_GFx_ImportData_Load_Acquire

// @f4 0x1421fc070
namespace ns_Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire {
// Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire(int* self)
{
    return *self;
}
}   // namespace ns_Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire

// @f4 0x1421fc080
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire();
};

void* Obj::Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FontDataUseNode_Load_Acquire

// @f4 0x1421fc090
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FrameBindData_Load_Acquire {
namespace Scaleform {
namespace GFx {
struct FrameBindData;
}

// Atomic value holder; the stored pointer is read with acquire semantics.
// src: PC_PDB_2019 0x1421fc090
template <class T>
class AtomicValueBase {
public:
    T Load_Acquire() const { return Value; }

    T Value;
};

} // namespace Scaleform

template class Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData*>;
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_FrameBindData_Load_Acquire

// @f4 0x1421fc0a0
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire();
};

void* Obj::Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ResourceDataNode_Load_Acquire

// @f4 0x1421fc0b0
namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire {
struct Obj
{
    void* f;
    void* Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire();
};

void* Obj::Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire()
{
    return f;
}
}   // namespace ns_Scaleform_AtomicValueBase_Scaleform_GFx_ImportData_Load_Acquire

// @f4 0x1421fc0c0
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogWarning {
class StreamLog
{
public:
    virtual void unknown000();
    virtual void unknown008(void* context, const char* format, va_list args);
};

struct LogContext
{
    uint32_t unknown000;
};

StreamLog* Scaleform_GFx_Stream_GetLog();

void Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogWarning(StreamLog* object, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    StreamLog* logger = Scaleform_GFx_Stream_GetLog();
    if (logger != NULL)
    {
        LogContext context;
        context.unknown000 = 0x21000;
        logger->unknown008(&context, format, args);
        va_end(args);
    }
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogWarning

// @f4 0x1421fc110
namespace ns_Scaleform_GFx_MatchFileNames {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
    }

    char operator[](unsigned __int64 index) const {
        return GetData()->Data[index];
    }
};

static inline int ToLowerAscii(char c) {
    int ch = c;
    if (ch >= 'A' && ch <= 'Z') {
        ch += 0x20;
    }
    return ch;
}

bool ComparePaths(const String& s1, const String& s2) {
    int i2 = static_cast<int>(s2.GetData()->Size) - 1;
    int i1 = static_cast<int>(s1.GetData()->Size) - 1;
    if ((i1 < 0 || i2 < 0) && i1 != i2) {
        return false;
    }
    while (i1 >= 0 && i2 >= 0) {
        char c1 = s1[i1];
        if (c1 == '\\' || c1 == '/') {
            char c2 = s2[i2];
            if (c2 == '\\' || c2 == '/') {
                return true;
            }
        }
        if (ToLowerAscii(c1) != ToLowerAscii(s2[i2])) {
            return false;
        }
        --i1;
        --i2;
    }
    if (i2 == i1) {
        return true;
    }
    char c = (i2 < i1) ? s1[i1] : s2[i2];
    return c == '\\' || c == '/';
}

}
}   // namespace ns_Scaleform_GFx_MatchFileNames

// @f4 0x1421fc200
namespace ns_Scaleform_Render_Font_MatchSubstituteFont {
namespace Scaleform {
class String { public: static int CompareNoCase(const char* a, const char* b); };
template <class C, int Stat>
class RefCountBase {
public:
    virtual ~RefCountBase();
    volatile int RefCount;
};
namespace Render {
class Font : public RefCountBase<Font, 75> {
public:
    enum { FF_Bold = 1, FF_Italic = 2, FF_BoldItalic = 3, FF_DeviceFont = 0x10, FF_CodePage_Mask = 0x300 };
    virtual const char* GetName() const;
    unsigned GetFontFlags() const { return FontFlags; }
    bool MatchFontFlags(unsigned matchFlags) const {
        unsigned matchMask = ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0) | (matchFlags & FF_DeviceFont) | FF_BoldItalic;
        return ((FontFlags & matchMask) == (matchFlags & (FF_CodePage_Mask | FF_DeviceFont | FF_BoldItalic)));
    }
    bool MatchFont(const char* name, unsigned matchFlags) const {
        return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
    }
    bool MatchSubstituteFont(Font* fd) const;
    float Ascent, Descent, Leading;   // 10
    unsigned FontFlags;               // 1c
};
}
}

// src: PC_PDB_2019 0x1421fc200
bool Scaleform::Render::Font::MatchSubstituteFont(Font* fd) const {
    unsigned matchFlags = fd->GetFontFlags() & (FF_CodePage_Mask | FF_BoldItalic);
    return MatchFont(fd->GetName(), matchFlags);
}
}   // namespace ns_Scaleform_Render_Font_MatchSubstituteFont

// @f4 0x1421fc2a0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_NotifyFrameUpdated {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xf8];
    Object2* mf8; // +0xf8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

void Scaleform_Mutex_DoLock(void*);
void Scaleform_WaitCondition_NotifyAll(void*);
void Scaleform_Mutex_Unlock(void*);

void Scaleform_GFx_MovieDataDef_LoadTaskData_NotifyFrameUpdated(Object* apArg1)
{
    void* value2 = apArg1->mf8;
    if (apArg1->mf8 != 0)
    {
        Object2* value = apArg1->mf8;
        Scaleform_Mutex_DoLock(&apArg1->mf8->m10);
        Scaleform_WaitCondition_NotifyAll(&apArg1->mf8->m38);
        Scaleform_Mutex_Unlock(&value->m10);
        value2 = value;
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_NotifyFrameUpdated

// @f4 0x1421fc330
namespace ns_Scaleform_GFx_MovieBindProcess_OnAbandon {
struct Object {
    uint8_t pad0[0x38];
    uint8_t* unk38;
};

void Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(void* target, int mode);

void Scaleform_GFx_MovieBindProcess_OnAbandon(Object* self, uint8_t flag) {
    uint8_t* target = self->unk38;
    if (target == 0)
        return;
    if (flag) {
        target[0xf8] = 1;
        return;
    }
    Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(target, 3);
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_OnAbandon

// @f4 0x1421fc360
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        uint8_t unknown000[0xe4];
        int32_t unknown0e4;
        uint8_t unknown0e8[4];
        uint8_t unknown0ec;
    };
};

}
}

void Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease(Scaleform::GFx::MovieDataDef::LoadTaskData* object)
{
    if (object->unknown0e4 <= 1)
        object->unknown0ec = 1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_OnMovieDataDefRelease

// @f4 0x1421fc380
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease {
extern void (*imp_EnterCriticalSection)(void*);
extern void (*imp_LeaveCriticalSection)(void*);

void Scaleform_Mutex_DoLock(void* p);
void Scaleform_WaitCondition_NotifyAll(void* p);
void Scaleform_Mutex_Unlock(void* p);

struct Inner {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Object {
    uint8_t unk00[0x18];
    Inner* unk18;
    uint64_t unk20;
    uint8_t unk28[0x20];
    CRITICAL_SECTION cs48;
    uint8_t unk70[0x8];
    uint64_t unk78;
    uint8_t unk80[0x18];
    CRITICAL_SECTION cs98;
    uint8_t unkC0[0x20];
    int32_t flagsE0;
    uint8_t unkE4[0x14];
    uint8_t flagF8;
};

void Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease(Object* object)
{
    imp_EnterCriticalSection(&object->cs48);
    object->unk78 = 0;
    imp_LeaveCriticalSection(&object->cs48);

    imp_EnterCriticalSection(&object->cs98);
    object->unk20 = 0;
    imp_LeaveCriticalSection(&object->cs98);

    if ((object->flagsE0 & 0xf) <= 1)
        object->flagF8 = 1;

    Inner* inner = object->unk18;
    void* target = inner->unk40;
    void* block = *(void**)((uint8_t*)target + 0xf8);
    if (block) {
        Scaleform_Mutex_DoLock((uint8_t*)block + 0x10);
        Scaleform_WaitCondition_NotifyAll((uint8_t*)*(void**)((uint8_t*)target + 0xf8) + 0x38);
        Scaleform_Mutex_Unlock((uint8_t*)block + 0x10);
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease

// @f4 0x1421fc420
namespace ns_Scaleform_GFx_DataAllocator_OverflowAlloc {
// src: PC_PDB_2019 0x1421fc420
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp line 74 (DataAllocator::OverflowAlloc)
// Layout: GFx_MovieDef.h (DataAllocator, Block); Kernel/SF_Memory.h (MemoryHeap, SF_HEAP_ALLOC expands to a heap Alloc call)

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void* Alloc(UPInt size, unsigned tags);
};

namespace GFx {

class DataAllocator
{
    struct Block
    {
        Block*      pNext;
    };

    enum AllocConstants
    {
        BlockSize = 8192 - sizeof(Block*) - 8
    };

    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;

    inline void* AllocIndividual(UPInt bytes);

public:
    void* OverflowAlloc(UPInt bytes);
};

inline void* DataAllocator::AllocIndividual(UPInt bytes)
{
    Block* pblock = (Block*) pHeap->Alloc(bytes + sizeof(Block), 0);
    if (!pblock)
        return 0;
    pblock->pNext = pAllocations;
    pAllocations = pblock;
    return pblock + 1;
}

void* DataAllocator::OverflowAlloc(UPInt bytes)
{
    if (bytes > BlockSize / 2)
        return AllocIndividual(bytes);

    if (bytes > BytesLeft)
    {
        Block* pblock = (Block*) pHeap->Alloc(BlockSize + sizeof(Block), 0);
        if (!pblock)
            return 0;
        pblock->pNext = pAllocations;
        pAllocations = pblock;
        pCurrent = (UByte*) (pblock + 1);
        BytesLeft = BlockSize;
    }

    void* pmem = pCurrent;
    pCurrent += bytes;
    BytesLeft -= bytes;

    return pmem;
}

} // namespace GFx

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DataAllocator_OverflowAlloc

// @f4 0x1421fc4f0
namespace ns_Scaleform_ArrayBase_PushBack_GFx_MovieDef {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_2(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_GFx_MovieDef(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_2(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_GFx_MovieDef

// @f4 0x1421fc550
namespace ns_Scaleform_ArrayBase_PushBack_GFx_MovieDef_2 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_3(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_GFx_MovieDef_2(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_3(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_GFx_MovieDef_2

// @f4 0x1421fc5b0
namespace ns_Scaleform_ArrayBase_PushBack_GFx_MovieDef_3 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_GFx_MovieDef_3(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_GFx_MovieDef_3

// @f4 0x1421fc610
namespace ns_Scaleform_ArrayBase_PushBack_Scaleform_String {
extern void Scaleform_String_ctor_Scaleform_String(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_5(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Scaleform_String(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_5((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] + -1) * 8;
  if (value1 != 0) {
    Scaleform_String_ctor_Scaleform_String((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Scaleform_String

// @f4 0x1421fc660
namespace ns_Scaleform_ArrayData_PushBack_Scaleform_GFx_FontResource {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { class FontResource; }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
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

        // src: PC_PDB_2019 0x1421fc660
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::FontResource*, AllocatorGH<GFx::FontResource*, 2>, ArrayDefaultPolicy>::PushBack(GFx::FontResource* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Scaleform_GFx_FontResource

// @f4 0x1421fc6e0
namespace ns_Scaleform_ArrayData_PushBack_Scaleform_GFx_MovieDataDef_SceneInfo {
// Scaleform types (not in shared headers; Q5 flagged, accepted)

namespace Scaleform {

template <class T, uint32_t N>
struct AllocatorLH {
    T stackData[N];
    T* pHeap;
};

struct ArrayDefaultPolicy {
    uint64_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    Allocator Allocator_;
    Policy Policy_;
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& val);
};

struct AllocatorDHBase {
    void* pHeap;
};

template <class T, uint32_t N>
struct AllocatorDH : AllocatorDHBase {
    T stackData[N];
};

// ArrayDataDH - the inner data of ArrayDH (32 bytes total)
template <class T, class Pol>
struct ArrayDataDH {
    T* Data;
    uint64_t Size;
    Pol Policy;
    void* pHeap;
};

template <class T, uint32_t N, class Pol>
struct ArrayDH {
    ArrayDataDH<T, Pol> Data;
};

struct StringDH {
    uint16_t* Data;
    void* pHeap;
};

namespace GFx {

namespace MovieDataDef {

struct FrameLabelInfo {
    uint16_t* Name;
    unsigned int Frame;
};

struct SceneInfo {
    StringDH Name;
    unsigned int Offset;
    unsigned int NumFrames;
    ArrayDH<FrameLabelInfo, 2, ArrayDefaultPolicy> Labels;
};

} // namespace MovieDataDef

} // namespace GFx

} // namespace Scaleform

// External declarations (callees by FUN_ address)
void __fastcall Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef(
    Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,
        Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* pArr,
    uint64_t newSize);

void __fastcall Scaleform_StringDH_CopyConstructHelper(
    Scaleform::StringDH* dst,
    const Scaleform::StringDH* src,
    void* heap);

void __fastcall Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(
    Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* srcData,
    uint64_t srcSize);

// PushBack implementation
template <>
void Scaleform::ArrayData<
    Scaleform::GFx::MovieDataDef::SceneInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
    Scaleform::ArrayDefaultPolicy>::PushBack(
    const Scaleform::GFx::MovieDataDef::SceneInfo& val) // src: PC_PDB_2019 0x1421fc6e0
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef(this, this, this->Size + 1);

    Scaleform::GFx::MovieDataDef::SceneInfo* pNew =
        &this->Data[this->Size - 1];

    if (pNew != nullptr) {
        Scaleform_StringDH_CopyConstructHelper(&pNew->Name, &val.Name, val.Name.pHeap);
        pNew->Offset = val.Offset;
        pNew->NumFrames = val.NumFrames;
        Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
            Scaleform::ArrayDefaultPolicy>* pLabels = &pNew->Labels.Data;
        pLabels->Data = nullptr;
        pLabels->Size = 0;
        pLabels->Policy.Capacity = 0;
        pLabels->pHeap = val.Labels.Data.pHeap;
        Scaleform_ArrayDataDH_Append_Scaleform_GFx_MovieDataDef_FrameLabelInfo_u_int64(pLabels, val.Labels.Data.Data, val.Labels.Data.Size);
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Scaleform_GFx_MovieDataDef_SceneInfo

// @f4 0x1421fc760
namespace ns_Scaleform_ArrayData_PushBack_GFx_MovieDef {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_2(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_GFx_MovieDef(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_2(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_GFx_MovieDef

// @f4 0x1421fc7c0
namespace ns_Scaleform_ArrayData_PushBack_GFx_MovieDef_2 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_3(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_GFx_MovieDef_2(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_3(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_GFx_MovieDef_2

// @f4 0x1421fc820
namespace ns_Scaleform_ArrayData_PushBack_GFx_MovieDef_3 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_GFx_MovieDef_3(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_4(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_GFx_MovieDef_3

// @f4 0x1421fc880
namespace ns_Scaleform_ArrayData_PushBack_Scaleform_String {
extern void Scaleform_String_ctor_Scaleform_String(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_5(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Scaleform_String(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_MovieDef_5((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] + -1) * 8;
  if (value1 != 0) {
    Scaleform_String_ctor_Scaleform_String((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Scaleform_String

// @f4 0x1421fcca0
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Release {
void Scaleform_RefCountImpl_Release(void*, void*);

void Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Release(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_Release(apArg2, apArg2);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_Release

// @f4 0x1421fccb0
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_Release {
void Scaleform_RefCountImpl_Release(void*, void*);

void Scaleform_GFx_GFxMovieDefImplKeyInterface_Release(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_Release(apArg2, apArg2);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_Release

// @f4 0x1421fccc0
namespace ns_Scaleform_GFx_LoadProcess_ReportProgress {
struct String
{
    void* m0;
    int m8;
    int mc;
    int m10;
    int m14;
};

struct TagInfo
{
    int m0;
    int m4;
    int m8;
    int mc;
};

struct Object5
{
    uint8_t pad0[0x8];
    volatile long m8;
};

struct MemoryHeap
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object5*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" String* Scaleform_String_ctor_Scaleform_String(String*, const String*, const TagInfo*, bool);

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(String*, bool);
};

struct Object2
{
    uint8_t pad0[0x28];
    Object4* m28;
};

struct LoadProcess
{
    uint8_t pad0[0x18];
    Object2* m18;

    void ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite);
};

void LoadProcess::ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite)
{
    Object4* pBindProcess = this->m18->m28;
    if (pBindProcess == 0)
        return;

    String str;
    int tag8 = tagInfo.m8;
    int tag12 = tagInfo.mc;
    int tag4 = tagInfo.m4;
    int tag0 = tagInfo.m0;

    Scaleform_String_ctor_Scaleform_String(&str, &fileURL, &tagInfo, calledFromDefSprite);
    str.m8 = tag0;
    str.mc = tag4;
    str.m10 = tag8;
    str.m14 = tag12;

    pBindProcess->vf2(&str, calledFromDefSprite);

    Object5* ref = (Object5*)(((uintptr_t)str.m0) & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m8) == 0)
        Scaleform_Memory_pGlobalHeap->vf12(ref);
}
}   // namespace ns_Scaleform_GFx_LoadProcess_ReportProgress

// @f4 0x1421fcda0
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef {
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
namespace GFx {
class FontResource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcda0
template <>
void ArrayDataBase<Scaleform::GFx::FontResource*, AllocatorGH<Scaleform::GFx::FontResource*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::FontResource*, 2> Allocator;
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
            Data = (Scaleform::GFx::FontResource**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::FontResource**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef

// @f4 0x1421fce40
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_2 {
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
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;

class TimelineDef
{
public:
    struct Frame
    {
        Scaleform::GFx::ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fce40
template <>
void ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2> Allocator;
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
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_2

// @f4 0x1421fcee0
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_3 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct SceneInfo { char pad[56]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1421fcee0
template void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_3

// @f4 0x1421fcf80
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_4 {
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

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcf80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_MovieDef_4

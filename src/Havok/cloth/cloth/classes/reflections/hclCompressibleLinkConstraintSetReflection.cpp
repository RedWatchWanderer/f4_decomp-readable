// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dfa3a0  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:71
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetLink()
{
}

// @f4 0x141dfa3f0  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:125
namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclCompressibleLinkConstraintSet;

struct hclCompressibleLinkConstraintSet
{
    virtual ~hclCompressibleLinkConstraintSet();
};

void cleanupLoadedObjecthclCompressibleLinkConstraintSet(hclCompressibleLinkConstraintSet* p)
{
    p->~hclCompressibleLinkConstraintSet();
}
}   // namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSet

// @f4 0x141dfa460  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.h:91
// The default constructor of hclCompressibleLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (20).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet();
    virtual ~hclCompressibleLinkConstraintSet();
};

hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet()
{
    type = 20;
}

// @f4 0x141dfa4a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSet {
struct hkArray_hclCompressibleLinkConstraintSet_Link {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclCompressibleLinkConstraintSet(hkArray_hclCompressibleLinkConstraintSet_Link* array) {
    const int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->m_data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->m_data = nullptr;
    array->m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSet

// @f4 0x141dfa510
namespace ns_hclCompressibleLinkConstraintSet_dtor {
// The engine's shared allocator singleton and its free entry (vtable slot 4).
// src: reasoned name
struct AllocatorVtbl {
    void* m_slots[4];
    void (*Free)(void* self, void* data, uint32_t bytes);  // 0x20
};

struct Allocator {
    AllocatorVtbl* m_vtbl;  // +0x00
};

extern "C" Allocator hkContainerHeapAllocator_s_alloc;

// Frees the shared data of the container.  src: reasoned name
extern "C" void hclConstraintSet_dtor(void* container);

// The small container: element block, size and the packed capacity word.
// src: reasoned name
struct hclCompressibleLinkConstraintSet {
    uint8_t m_pad00[0x20];
    void* m_links_m_data;        // +0x20
    uint32_t m_links_m_size;    // +0x28
    uint32_t m_links_m_capacityAndFlags;  // +0x2c (sign bit: inline storage)
};

// Frees the heap block and resets the container to its inline state.
// src: reasoned name
void ClearSmallContainer(hclCompressibleLinkConstraintSet* self)
{
    self->m_links_m_size = 0;

    if ((int32_t)self->m_links_m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_s_alloc.m_vtbl->Free(&hkContainerHeapAllocator_s_alloc, self->m_links_m_data,
                                   (uint32_t)(self->m_links_m_capacityAndFlags & 0x3FFFFFFF) * 16);

    self->m_links_m_data = NULL;
    self->m_links_m_capacityAndFlags = 0x80000000;

    hclConstraintSet_dtor(self);
}
}   // namespace ns_hclCompressibleLinkConstraintSet_dtor

// @f4 0x141dfa580  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.h:30
namespace ns_hclCompressibleLinkConstraintSet_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclCompressibleLinkConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclCompressibleLinkConstraintSet_operator_delete

// @f4 0x141dfa5d0
namespace ns_hclCompressibleLinkConstraintSet_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct hkArray_hclCompressibleLinkConstraintSet_Link {void* m_data;int m_size;unsigned m_capacityAndFlags;void release(unsigned elementSize){unsigned cap=m_capacityAndFlags;m_size=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(m_data,(cap&0x3fffffffu)*elementSize);m_data=0;m_capacityAndFlags=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void blockFree(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};struct hclCompressibleLinkConstraintSet{void* vtable;unsigned short field08,size;unsigned field0c;void* m_name;void* field18;hkArray_hclCompressibleLinkConstraintSet_Link m_links;void hclConstraintSet_dtor();hclCompressibleLinkConstraintSet* hclCompressibleLinkConstraintSet_scalar_deleting_dtor(unsigned);};hclCompressibleLinkConstraintSet* hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet_scalar_deleting_dtor(unsigned flags){m_links.release(16);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->blockFree(this,bytes);}return this;}
}   // namespace ns_hclCompressibleLinkConstraintSet_scalar_deleting_dtor

// @f4 0x141dfa670  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void Destroy();
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* buffer, uint32_t bytes);
    virtual void bufFree(void* buffer, uint32_t bytes);
};

struct hkArrayBase_hclCompressibleLinkConstraintSet_Link
{
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;

    void hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate(hkMemoryAllocator* allocator);
};

void hkArrayBase_hclCompressibleLinkConstraintSet_Link::hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate(hkMemoryAllocator* alloc)
{
    int32_t capacity = m_capacityAndFlags;
    m_size = 0;
    if (capacity >= 0)
        alloc->bufFree(m_data, (capacity & 0x3fffffffu) * 16u);
    m_data = 0;
    m_capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate

// @f4 0x141dfa6e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSet {
struct hkMemoryAllocator
{
    virtual void Reserve();
    virtual void Commit();
    virtual void Allocate();
    virtual void Reallocate();
    virtual void bufFree(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hclCompressibleLinkConstraintSet_Link
{
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSet(hkArray_hclCompressibleLinkConstraintSet_Link* array)
{
    const int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, (static_cast<uint32_t>(capacityAndFlags) & 0x3fffffffu) * 16u);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = INT_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSet

// @f4 0x142b0c030  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:109
extern unsigned char hclCompressibleLinkConstraintSetClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetClass, "hclCompressibleLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclCompressibleLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0c0a0  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:61
extern unsigned char hclCompressibleLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetLinkClass, "hclCompressibleLinkConstraintSetLink", 0, 16, 0, 0, 0, 0, hclCompressibleLinkConstraintSet_LinkClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b0c100  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:151
extern const char* hclCompressibleLinkConstraintSetTypeInfo;
extern const char* hclCompressibleLinkConstraintSetTypeInfo_m_scopedName;
extern void* hclCompressibleLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclCompressibleLinkConstraintSetTypeInfo_m_size;
void* getVtablehclCompressibleLinkConstraintSet();
void finishLoadedObjecthclCompressibleLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSet(void* apObject);

void init_hclCompressibleLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSet();
	hclCompressibleLinkConstraintSetTypeInfo = "hclCompressibleLinkConstraintSet";
	hclCompressibleLinkConstraintSetTypeInfo_m_scopedName = "!hclCompressibleLinkConstraintSet";
	hclCompressibleLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCompressibleLinkConstraintSet;
	hclCompressibleLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCompressibleLinkConstraintSet;
	hclCompressibleLinkConstraintSetTypeInfo_m_vtable = pType;
	hclCompressibleLinkConstraintSetTypeInfo_m_size = 0x30;
}

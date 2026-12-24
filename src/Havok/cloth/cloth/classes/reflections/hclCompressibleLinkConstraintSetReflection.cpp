// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa3a0
namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetLink {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetLink()
{
}
}   // namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetLink

// @f4 0x141dfa3f0
namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCompressibleLinkConstraintSet(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSet

// @f4 0x141dfa460
namespace ns_hclCompressibleLinkConstraintSet_ctor_hkFinishLoadedObjectFlag {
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
}   // namespace ns_hclCompressibleLinkConstraintSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfa4a0
namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSet {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclCompressibleLinkConstraintSet(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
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
struct SmallContainer {
    uint8_t m_pad00[0x20];
    void* m_pData;        // +0x20
    uint32_t m_size28;    // +0x28
    uint32_t m_capacity2c;  // +0x2c (sign bit: inline storage)
};

// Frees the heap block and resets the container to its inline state.
// src: reasoned name
void ClearSmallContainer(SmallContainer* self)
{
    self->m_size28 = 0;

    if ((int32_t)self->m_capacity2c >= 0)
        hkContainerHeapAllocator_s_alloc.m_vtbl->Free(&hkContainerHeapAllocator_s_alloc, self->m_pData,
                                   (uint32_t)(self->m_capacity2c & 0x3FFFFFFF) * 16);

    self->m_pData = NULL;
    self->m_capacity2c = 0x80000000;

    hclConstraintSet_dtor(self);
}
}   // namespace ns_hclCompressibleLinkConstraintSet_dtor

// @f4 0x141dfa580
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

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
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void hclConstraintSet_dtor();Owner* hclCompressibleLinkConstraintSet_scalar_deleting_dtor(unsigned);};Owner* Owner::hclCompressibleLinkConstraintSet_scalar_deleting_dtor(unsigned flags){array.release(16);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclCompressibleLinkConstraintSet_scalar_deleting_dtor

// @f4 0x141dfa670
namespace ns_hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate {
struct ArrayAllocator
{
    virtual void Destroy();
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* buffer, uint32_t bytes);
    virtual void Free(void* buffer, uint32_t bytes);
};

struct BlockArray
{
    void* entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate(ArrayAllocator* allocator);
};

void BlockArray::hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate(ArrayAllocator* allocator)
{
    int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        allocator->Free(entries, (capacity & 0x3fffffffu) * 16u);
    entries = 0;
    capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArrayBase_hclCompressibleLinkConstraintSet_Link_clearAndDeallocate

// @f4 0x141dfa6e0
namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSet {
struct ArrayAllocator
{
    virtual void Reserve();
    virtual void Commit();
    virtual void Allocate();
    virtual void Reallocate();
    virtual void Free(void* memory, uint32_t bytes);
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct InlineArrayStorage
{
    void* entries;
    uint32_t count;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSet(InlineArrayStorage* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        ArrayAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(array->entries, (static_cast<uint32_t>(capacityAndFlags) & 0x3fffffffu) * 16u);
    }
    array->entries = 0;
    array->capacityAndFlags = INT_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSet

// @f4 0x142b0c030
namespace ns_init_hclCompressibleLinkConstraintSetClass {
extern unsigned char hclCompressibleLinkConstraintSetClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetClass, "hclCompressibleLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclCompressibleLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetClass

// @f4 0x142b0c0a0
namespace ns_init_hclCompressibleLinkConstraintSetLinkClass {
extern unsigned char hclCompressibleLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetLinkClass, "hclCompressibleLinkConstraintSetLink", 0, 16, 0, 0, 0, 0, hclCompressibleLinkConstraintSet_LinkClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetLinkClass

// @f4 0x142b0c100
namespace ns_init_hclCompressibleLinkConstraintSetTypeInfo {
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
}   // namespace ns_init_hclCompressibleLinkConstraintSetTypeInfo

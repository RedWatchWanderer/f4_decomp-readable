// Functions of Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02150
namespace ns_hclStandardLinkConstraintSet_staticClass {
extern char hclStandardLinkConstraintSetClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclStandardLinkConstraintSet_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclStandardLinkConstraintSet_staticClass() const
{
    return &hclStandardLinkConstraintSetClass;
}
}   // namespace ns_hclStandardLinkConstraintSet_staticClass

// @f4 0x141e02160
namespace ns_hclStandardLinkConstraintSet_Link_staticClass {
extern char hclStandardLinkConstraintSetLinkClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclStandardLinkConstraintSet_Link_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclStandardLinkConstraintSet_Link_staticClass() const
{
    return &hclStandardLinkConstraintSetLinkClass;
}
}   // namespace ns_hclStandardLinkConstraintSet_Link_staticClass

// @f4 0x141e02170
namespace ns_cleanupLoadedObjecthclStandardLinkConstraintSetLink {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStandardLinkConstraintSetLink()
{
}
}   // namespace ns_cleanupLoadedObjecthclStandardLinkConstraintSetLink

// @f4 0x141e021c0
namespace ns_cleanupLoadedObjecthclStandardLinkConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStandardLinkConstraintSet(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclStandardLinkConstraintSet

// @f4 0x141e02230
namespace ns_hclStandardLinkConstraintSet_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclStandardLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet();
    virtual ~hclStandardLinkConstraintSet();
};

hclStandardLinkConstraintSet::hclStandardLinkConstraintSet()
{
    type = 1;
}
}   // namespace ns_hclStandardLinkConstraintSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e02270
namespace ns_hkArray_hclStandardLinkConstraintSet_Link_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclStandardLinkConstraintSet_Link_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclStandardLinkConstraintSet_Link_hkContainerHeapAllocator_dtor

// @f4 0x141e022e0
namespace ns_hclStandardLinkConstraintSet_dtor {
extern "C" void hclConstraintSet_dtor(void* self);
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    uint8_t unk00[0x20];
    void* data;
    uint32_t size;
    int32_t capacity;
};

extern "C" void hclStandardLinkConstraintSet_dtor(Cls* self)
{
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        void* data = self->data;
        uint32_t count = static_cast<uint32_t>(cap & 0x3FFFFFFF);
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&hkContainerHeapAllocator_s_alloc, data, count * 12);
    }
    self->data = nullptr;
    self->capacity = static_cast<int32_t>(0x80000000U);
    hclConstraintSet_dtor(self);
}
}   // namespace ns_hclStandardLinkConstraintSet_dtor

// @f4 0x141e02350
namespace ns_hclStandardLinkConstraintSet_operator_delete {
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
void hclStandardLinkConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclStandardLinkConstraintSet_operator_delete

// @f4 0x141e023a0
namespace ns_hclStandardLinkConstraintSet_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void hclConstraintSet_dtor();Owner* hclStandardLinkConstraintSet_scalar_deleting_dtor(unsigned);};Owner* Owner::hclStandardLinkConstraintSet_scalar_deleting_dtor(unsigned flags){array.release(12);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclStandardLinkConstraintSet_scalar_deleting_dtor

// @f4 0x141e02440
namespace ns_hkArrayBase_hclStandardLinkConstraintSet_Link_clearAndDeallocate {
struct Element { unsigned int values[3]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclStandardLinkConstraintSet_Link_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hclStandardLinkConstraintSet_Link_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclStandardLinkConstraintSet_Link_clearAndDeallocate

// @f4 0x141e024a0
namespace ns_hkArray_clearAndDeallocate_hclStandardLinkConstraintSet {
// hkArray_clearAndDeallocate_hclStandardLinkConstraintSet: empties a Havok-style array of 12-byte elements and frees the storage it owns to
// the global allocator, leaving it empty and marked as not owning storage.

class HavokAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void BlockFree(void* a_block, int a_bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct Element12
{
    unsigned char pad00[0xc];
};

struct Element12Array
{
    void hkArray_clearAndDeallocate_hclStandardLinkConstraintSet();

    Element12* data;
    int size;
    int capacityAndFlags;
};

void Element12Array::hkArray_clearAndDeallocate_hclStandardLinkConstraintSet()
{
    size = 0;
    if (capacityAndFlags >= 0) {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->BlockFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element12));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclStandardLinkConstraintSet

// @f4 0x142b0ebb0
namespace ns_init_hclStandardLinkConstraintSetClass {
extern unsigned char hclStandardLinkConstraintSetClass_Members[];
extern unsigned char hclStandardLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetClass, "hclStandardLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclStandardLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetClass

// @f4 0x142b0ec20
namespace ns_init_hclStandardLinkConstraintSetLinkClass {
extern unsigned char hclStandardLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclStandardLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetLinkClass, "hclStandardLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, hclStandardLinkConstraintSet_LinkClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclStandardLinkConstraintSetLinkClass

// @f4 0x142b0ec80
namespace ns_init_hclStandardLinkConstraintSetTypeInfo {
extern const char* hclStandardLinkConstraintSetTypeInfo;
extern const char* hclStandardLinkConstraintSetTypeInfo_m_scopedName;
extern void* hclStandardLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclStandardLinkConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclStandardLinkConstraintSetTypeInfo_m_size;
void* getVtablehclStandardLinkConstraintSet();
void finishLoadedObjecthclStandardLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclStandardLinkConstraintSet(void* apObject);

void init_hclStandardLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclStandardLinkConstraintSet();
	hclStandardLinkConstraintSetTypeInfo = "hclStandardLinkConstraintSet";
	hclStandardLinkConstraintSetTypeInfo_m_scopedName = "!hclStandardLinkConstraintSet";
	hclStandardLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStandardLinkConstraintSet;
	hclStandardLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStandardLinkConstraintSet;
	hclStandardLinkConstraintSetTypeInfo_m_vtable = pType;
	hclStandardLinkConstraintSetTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hclStandardLinkConstraintSetTypeInfo

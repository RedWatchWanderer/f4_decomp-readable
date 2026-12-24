// Functions of Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df43a0
namespace ns_hclBendLinkConstraintSet_staticClass {
extern char hclBendLinkConstraintSetClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclBendLinkConstraintSet_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclBendLinkConstraintSet_staticClass() const
{
    return &hclBendLinkConstraintSetClass;
}
}   // namespace ns_hclBendLinkConstraintSet_staticClass

// @f4 0x141df43b0
namespace ns_hclBendLinkConstraintSet_Link_staticClass {
extern char hclBendLinkConstraintSetLinkClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclBendLinkConstraintSet_Link_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclBendLinkConstraintSet_Link_staticClass() const
{
    return &hclBendLinkConstraintSetLinkClass;
}
}   // namespace ns_hclBendLinkConstraintSet_Link_staticClass

// @f4 0x141df43c0
namespace ns_cleanupLoadedObjecthclBendLinkConstraintSetLink {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendLinkConstraintSetLink()
{
}
}   // namespace ns_cleanupLoadedObjecthclBendLinkConstraintSetLink

// @f4 0x141df4410
namespace ns_cleanupLoadedObjecthclBendLinkConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendLinkConstraintSet(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBendLinkConstraintSet

// @f4 0x141df4480
namespace ns_hclBendLinkConstraintSet_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclBendLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (3).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet();
    virtual ~hclBendLinkConstraintSet();
};

hclBendLinkConstraintSet::hclBendLinkConstraintSet()
{
    type = 3;
}
}   // namespace ns_hclBendLinkConstraintSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df44c0
namespace ns_hkArray_hclBendLinkConstraintSet_Link_hkContainerHeapAllocator_dtor {
// The engine's dynamic array storage, the layout Havok's containers use: a block
// pointer, an element count, and a word holding the capacity in its low 30 bits
// and two flags on top.  src: reasoned name (project symbol hkArrayStorage)
struct hkArrayStorage {
    void* data;                // +0x00
    int32_t size;              // +0x08
    int32_t capacityAndFlags;  // +0x0C

    void RemoveAll();
};

// The allocator interface the array releases its block through.
// src: RTTI (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void* blockRealloc(void* block, int32_t oldNumBytes, int32_t newNumBytes);
    virtual void blockAllocBatch(void** blocks, int32_t numBlocks, int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

// The process-wide heap allocator, the object at this address.
// src: RTTI (hkContainerHeapAllocator::Allocator vtable)
class hkContainerHeapAllocatorAllocator : public hkMemoryAllocator {
};

extern hkContainerHeapAllocatorAllocator hkContainerHeapAllocator_s_alloc;

// Drops every element and releases the block the array owns.  The top flag bit
// marks storage the array did not allocate, which it only forgets.
// src: reasoned name (Havok hkArray removeAll)
void hkArrayStorage::RemoveAll()
{
    size = 0;
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
    if (capacityAndFlags >= 0)
        allocator.blockFree(data, (capacityAndFlags & 0x3FFFFFFF) * 20);
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_hclBendLinkConstraintSet_Link_hkContainerHeapAllocator_dtor

// @f4 0x141df4530
namespace ns_hclBendLinkConstraintSet_dtor {
extern "C" void hclConstraintSet_dtor(void* self);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct hclBendLinkConstraintSet_dtor_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" void hclBendLinkConstraintSet_dtor(hclBendLinkConstraintSet_dtor_Struct* self)
{
    uint32_t flags = self->unk2c;
    self->unk28 = 0;
    if ((int32_t)flags >= 0) {
        void* data = self->unk20;
        uint32_t count = flags & 0x3FFFFFFF;
        void* vtable = *(void**)hkContainerHeapAllocator_s_alloc;
        uint32_t size = (count + count * 4) << 2;
        typedef void (*FUN_VTABLE_FREE)(void*, void*, uint32_t);
        FUN_VTABLE_FREE func = (FUN_VTABLE_FREE)(*(void**)((uint8_t*)vtable + 0x20));
        func(hkContainerHeapAllocator_s_alloc, data, size);
    }
    self->unk20 = nullptr;
    self->unk2c = 0x80000000;
    hclConstraintSet_dtor(self);
}
}   // namespace ns_hclBendLinkConstraintSet_dtor

// @f4 0x141df45a0
namespace ns_hclBendLinkConstraintSet_operator_delete {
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
void hclBendLinkConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBendLinkConstraintSet_operator_delete

// @f4 0x141df45f0
namespace ns_hclBendLinkConstraintSet_scalar_deleting_dtor {
// Reference: saved FNV hkawaveletcompressedanimationclass.cpp ClearAndNotify; own task0851 allocator/TLS helper. Target stride20, prefix20, base and fallbacksize30.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Entry {unsigned a,b,c,d,e;};
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void slot1();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Owner {void* vtable;unsigned short field8,size;unsigned fieldc;
void* field10;
void* field18;
Array array;void hclConstraintSet_dtor();Owner* hclBendLinkConstraintSet_scalar_deleting_dtor(unsigned);};
Owner* Owner::hclBendLinkConstraintSet_scalar_deleting_dtor(unsigned flags){array.Clear(&hkContainerHeapAllocator_s_alloc);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclBendLinkConstraintSet_scalar_deleting_dtor

// @f4 0x141df4690
namespace ns_hkArrayBase_hclBendLinkConstraintSet_Link_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hclBendLinkConstraintSet_Link_clearAndDeallocate(MemoryInterface& memory);
};
void Buffer::hkArrayBase_hclBendLinkConstraintSet_Link_clearAndDeallocate(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*20);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hclBendLinkConstraintSet_Link_clearAndDeallocate

// @f4 0x141df46f0
namespace ns_hkArray_clearAndDeallocate_hclBendLinkConstraintSetReflection {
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

void hkArray_clearAndDeallocate_hclBendLinkConstraintSetReflection(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBendLinkConstraintSetReflection

// @f4 0x142b0abf0
namespace ns_init_hclBendLinkConstraintSetClass {
extern unsigned char hclBendLinkConstraintSetClass_Members[];
extern unsigned char hclBendLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetClass()
{
    hkClass_ctor(hclBendLinkConstraintSetClass, "hclBendLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclBendLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBendLinkConstraintSetClass

// @f4 0x142b0ac60
namespace ns_init_hclBendLinkConstraintSetLinkClass {
extern unsigned char hclBendLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclBendLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclBendLinkConstraintSetLinkClass, "hclBendLinkConstraintSetLink", 0, 20, 0, 0, 0, 0, hclBendLinkConstraintSet_LinkClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBendLinkConstraintSetLinkClass

// @f4 0x142b0acc0
namespace ns_init_hclBendLinkConstraintSetTypeInfo {
void finishLoadedObjecthclBendLinkConstraintSet(void* object, int finishing);
void cleanupLoadedObjecthclBendLinkConstraintSet(void* object);
const void* getVtablehclBendLinkConstraintSet();

extern const char* hclBendLinkConstraintSetTypeInfo;
extern const char* hclBendLinkConstraintSetTypeInfo_m_scopedName;
extern void (*hclBendLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction)(void*, int);
extern void (*hclBendLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction)(void*);
extern const void* hclBendLinkConstraintSetTypeInfo_m_vtable;
extern size_t hclBendLinkConstraintSetTypeInfo_m_size;

void init_hclBendLinkConstraintSetTypeInfo()
{
    const void* vtable = getVtablehclBendLinkConstraintSet();
    hclBendLinkConstraintSetTypeInfo = "hclBendLinkConstraintSet";
    hclBendLinkConstraintSetTypeInfo_m_scopedName = "!hclBendLinkConstraintSet";
    hclBendLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBendLinkConstraintSet;
    hclBendLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBendLinkConstraintSet;
    hclBendLinkConstraintSetTypeInfo_m_vtable = vtable;
    hclBendLinkConstraintSetTypeInfo_m_size = 48;
}
}   // namespace ns_init_hclBendLinkConstraintSetTypeInfo

// Functions of Havok/cloth/cloth/classes/reflections/hclUpdateSomeVertexFramesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e04550
namespace ns_cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle()
{
}
}   // namespace ns_cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle

// @f4 0x141e045a0
namespace ns_cleanupLoadedObjecthclUpdateSomeVertexFramesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclUpdateSomeVertexFramesOperator

// @f4 0x141e04610
namespace ns_hclUpdateSomeVertexFramesOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclUpdateSomeVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator();
    virtual ~hclUpdateSomeVertexFramesOperator();
};

hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator()
{
    type = 13;
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e04650
namespace ns_hkArray_dtor_hclUpdateSomeVertexFramesOperator {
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

void hkArray_dtor_hclUpdateSomeVertexFramesOperator(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclUpdateSomeVertexFramesOperator

// @f4 0x141e046c0
namespace ns_hclUpdateSomeVertexFramesOperator_dtor {
// src: RTTI hclUpdateSomeVertexFramesOperator -> hclOperator -> hkBaseObject; FNV owned-array teardown reference.
extern const unsigned char hclUpdateSomeVertexFramesOperator_vftable[];
extern const unsigned char hclOperator_vftable[];
extern const unsigned char hkBaseObject_vftable[];
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple{unsigned short a,b,c;};template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Member{void* value;void hkStringPtr_dtor();};struct OperatorView{const void* vptr;void* field8;Member member;void* field18;Array<Triple> array20;Array<unsigned short> array30,array40,array50;Array<unsigned char> array60;Array<unsigned short> array70;Array<unsigned> array80,array90,arraya0;void hclUpdateSomeVertexFramesOperator_dtor();};
void OperatorView::hclUpdateSomeVertexFramesOperator_dtor(){vptr=hclUpdateSomeVertexFramesOperator_vftable;arraya0.Clear(hkContainerHeapAllocator_s_alloc);array90.Clear(hkContainerHeapAllocator_s_alloc);array80.Clear(hkContainerHeapAllocator_s_alloc);array70.Clear(hkContainerHeapAllocator_s_alloc);array60.Clear(hkContainerHeapAllocator_s_alloc);array50.Clear(hkContainerHeapAllocator_s_alloc);array40.Clear(hkContainerHeapAllocator_s_alloc);array30.Clear(hkContainerHeapAllocator_s_alloc);array20.Clear(hkContainerHeapAllocator_s_alloc);vptr=hclOperator_vftable;member.hkStringPtr_dtor();vptr=hkBaseObject_vftable;}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_dtor

// @f4 0x141e04930
namespace ns_hclUpdateSomeVertexFramesOperator_operator_delete {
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
void hclUpdateSomeVertexFramesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_operator_delete

// @f4 0x141e049e0
namespace ns_hkArrayBase_clearAndDeallocate_hclUpdateSomeVertexFramesOperator {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclUpdateSomeVertexFramesOperator {
public:
    // class key unknown (no RTTI)
    struct Triangle {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclUpdateSomeVertexFramesOperator::Triangle)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclUpdateSomeVertexFramesOperator

// @f4 0x141e04a40
namespace ns_hkArray_clearAndDeallocate_hclUpdateSomeVertexFramesOperator {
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

void hkArray_clearAndDeallocate_hclUpdateSomeVertexFramesOperator(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclUpdateSomeVertexFramesOperator

// @f4 0x142b0fd80
namespace ns_init_hclUpdateSomeVertexFramesOperatorClass {
extern unsigned char hclUpdateSomeVertexFramesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclUpdateSomeVertexFramesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclUpdateSomeVertexFramesOperatorClass()
{
    hkClass_ctor(hclUpdateSomeVertexFramesOperatorClass, "hclUpdateSomeVertexFramesOperator", hclOperatorClass, 192, 0, 0, 0, 0, hclUpdateSomeVertexFramesOperatorClass_Members, 14, 0, 0, 0, 3);
}
}   // namespace ns_init_hclUpdateSomeVertexFramesOperatorClass

// @f4 0x142b0fdf0
namespace ns_init_hclUpdateSomeVertexFramesOperatorTriangleClass {
extern unsigned char hclUpdateSomeVertexFramesOperator_TriangleClass_Members[];
extern unsigned char hclUpdateSomeVertexFramesOperatorTriangleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclUpdateSomeVertexFramesOperatorTriangleClass()
{
    hkClass_ctor(hclUpdateSomeVertexFramesOperatorTriangleClass, "hclUpdateSomeVertexFramesOperatorTriangle", 0, 6, 0, 0, 0, 0, hclUpdateSomeVertexFramesOperator_TriangleClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclUpdateSomeVertexFramesOperatorTriangleClass

// @f4 0x142b0fe50
namespace ns_init_hclUpdateSomeVertexFramesOperatorTypeInfo {
extern const void* hclUpdateSomeVertexFramesOperatorTypeInfo;
extern const void* hclUpdateSomeVertexFramesOperatorTypeInfo_m_scopedName;
extern void (*hclUpdateSomeVertexFramesOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclUpdateSomeVertexFramesOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclUpdateSomeVertexFramesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclUpdateSomeVertexFramesOperatorTypeInfo_m_size;
extern char str_hclUpdateSomeVertexFramesOperator[];
extern char str_hclUpdateSomeVertexFramesOperator_2[];
void* getVtablehclUpdateSomeVertexFramesOperator();
void finishLoadedObjecthclUpdateSomeVertexFramesOperator();
void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator();

void init_hclUpdateSomeVertexFramesOperatorTypeInfo()
{
	void* pResult = getVtablehclUpdateSomeVertexFramesOperator();
	hclUpdateSomeVertexFramesOperatorTypeInfo = str_hclUpdateSomeVertexFramesOperator;
	hclUpdateSomeVertexFramesOperatorTypeInfo_m_scopedName = str_hclUpdateSomeVertexFramesOperator_2;
	hclUpdateSomeVertexFramesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclUpdateSomeVertexFramesOperator;
	hclUpdateSomeVertexFramesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclUpdateSomeVertexFramesOperator;
	hclUpdateSomeVertexFramesOperatorTypeInfo_m_vtable = pResult;
	hclUpdateSomeVertexFramesOperatorTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hclUpdateSomeVertexFramesOperatorTypeInfo

// Functions of Havok/cloth/cloth/classes/reflections/hclMoveParticlesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfcb00
namespace ns_cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair()
{
}
}   // namespace ns_cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair

// @f4 0x141dfcb50
namespace ns_cleanupLoadedObjecthclMoveParticlesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMoveParticlesOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclMoveParticlesOperator

// @f4 0x141dfcb60
namespace ns_getVtablehclMoveParticlesOperator {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclOperator_vftable[];
extern const void* const hclMoveParticlesOperator_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclMoveParticlesOperator()
{
    ConstraintSet object;
    object.vftable = hclOperator_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(object.name, 0);
    return hclMoveParticlesOperator_vftable;
}
}   // namespace ns_getVtablehclMoveParticlesOperator

// @f4 0x141dfcbc0
namespace ns_hclMoveParticlesOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclMoveParticlesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (11).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator();
    virtual ~hclMoveParticlesOperator();
};

hclMoveParticlesOperator::hclMoveParticlesOperator()
{
    type = 11;
}
}   // namespace ns_hclMoveParticlesOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfcc00
namespace ns_hkArray_dtor_hclMoveParticlesOperatorReflection {
// src: Havok 2014.1.0 SDK
// The virtual slots of hkMemoryAllocator up to bufFree, in the SDK's declaration order.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok 2014.1.0 SDK
// The array header of hkArray: element storage, element count, and capacity with flag bits.
struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok 2014.1.0 SDK
const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

// Empties the array, frees its storage unless the array does not own it, then leaves it with no storage.
void hkArray_dtor_hclMoveParticlesOperatorReflection(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_dtor_hclMoveParticlesOperatorReflection

// @f4 0x141dfcc70
namespace ns_hclMoveParticlesOperator_dtor {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->bufFree(p, numBytes);
}

// A Havok dynamic array; capacity's top bit means the buffer is not owned.  src: Havok SDK
template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            FreeBuffer(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr;
void hkStringPtr_dtor(hkStringPtr* string) throw();

// A string pointer whose low bit marks ownership.  src: Havok SDK
struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr() throw() { hkStringPtr_dtor(this); }
};

// src: RTTI; layout: Havok SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclMoveParticlesOperator : public hclOperator {
public:
    virtual ~hclMoveParticlesOperator() throw();

    hkArray<uint32_t> m_entries;
};

hclMoveParticlesOperator::~hclMoveParticlesOperator() throw()
{
}
}   // namespace ns_hclMoveParticlesOperator_dtor

// @f4 0x141dfcd00
namespace ns_hclMoveParticlesOperator_operator_delete {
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
void hclMoveParticlesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclMoveParticlesOperator_operator_delete

// @f4 0x141dfcd50
namespace ns_hclMoveParticlesOperator_scalar_deleting_dtor {
// Header Havok puts in front of every reference-counted allocation; the high half of
// m_memSizeAndRefCount remembers the block size.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The per-thread router; slot 11 is the heap allocator.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

extern void hclMoveParticlesOperator_dtor(hkReferencedObject* p);

// hclMoveParticlesOperator scalar deleting destructor: destroys the object and, when the
// flags ask for it, returns its storage to the thread's heap allocator.
// src: RTTI hclMoveParticlesOperator
hkReferencedObject* hclMoveParticlesOperator_scalar_deleting_dtor(hkReferencedObject* p, int flags)
{
    hclMoveParticlesOperator_dtor(p);
    if (flags & 1)
    {
        unsigned int size = 56;
        if (p->m_memSizeAndFlags != (unsigned short)0xffff)
            size = p->m_memSizeAndFlags;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(p, (int)size);
    }
    return p;
}
}   // namespace ns_hclMoveParticlesOperator_scalar_deleting_dtor

// @f4 0x141dfcdb0
namespace ns_hkArrayBase_clearAndDeallocate_hclMoveParticlesOperatorReflection {
typedef float Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hclMoveParticlesOperatorReflection(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hclMoveParticlesOperatorReflection(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclMoveParticlesOperatorReflection

// @f4 0x141dfce20
namespace ns_hkArray_clearAndDeallocate_hclMoveParticlesOperatorReflection {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclMoveParticlesOperatorReflection(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclMoveParticlesOperatorReflection

// @f4 0x142b0ccd0
namespace ns_init_hclMoveParticlesOperatorClass {
extern char hclMoveParticlesOperatorClass;
extern char hclOperatorClass;
extern char hclMoveParticlesOperatorEnums;
extern char hclMoveParticlesOperatorClass_Members;

extern void hkClass_ctor(void* registry, const char* name, void* owner, int size,
                          void* a5, int a6, void* a7, int a8, void* a9, int a10,
                          void* a11, void* a12, int a13, int a14);

void init_hclMoveParticlesOperatorClass(void)
{
    hkClass_ctor(&hclMoveParticlesOperatorClass, "hclMoveParticlesOperator", &hclOperatorClass, 0x38,
                  nullptr, 0, &hclMoveParticlesOperatorEnums, 1, &hclMoveParticlesOperatorClass_Members, 3,
                  nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hclMoveParticlesOperatorClass

// @f4 0x142b0cd40
namespace ns_init_hclMoveParticlesOperatorTypeInfo {
extern const void* hclMoveParticlesOperatorTypeInfo;
extern const void* hclMoveParticlesOperatorTypeInfo_m_scopedName;
extern void (*hclMoveParticlesOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclMoveParticlesOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclMoveParticlesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclMoveParticlesOperatorTypeInfo_m_size;
extern char string_1602[];
extern char string_2218[];
void* getVtablehclMoveParticlesOperator();
void finishLoadedObjecthclMoveParticlesOperator();
void cleanupLoadedObjecthclMoveParticlesOperator();

void init_hclMoveParticlesOperatorTypeInfo()
{
	void* pResult = getVtablehclMoveParticlesOperator();
	hclMoveParticlesOperatorTypeInfo = string_1602;
	hclMoveParticlesOperatorTypeInfo_m_scopedName = string_2218;
	hclMoveParticlesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclMoveParticlesOperator;
	hclMoveParticlesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclMoveParticlesOperator;
	hclMoveParticlesOperatorTypeInfo_m_vtable = pResult;
	hclMoveParticlesOperatorTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hclMoveParticlesOperatorTypeInfo

// @f4 0x142b0cda0
namespace ns_init_hclMoveParticlesOperatorVertexParticlePairClass {
extern unsigned char hclMoveParticlesOperator_VertexParticlePairClass_Members[];
extern unsigned char hclMoveParticlesOperatorVertexParticlePairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMoveParticlesOperatorVertexParticlePairClass()
{
    hkClass_ctor(hclMoveParticlesOperatorVertexParticlePairClass, "hclMoveParticlesOperatorVertexParticlePair", 0, 4, 0, 0, 0, 0, hclMoveParticlesOperator_VertexParticlePairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclMoveParticlesOperatorVertexParticlePairClass

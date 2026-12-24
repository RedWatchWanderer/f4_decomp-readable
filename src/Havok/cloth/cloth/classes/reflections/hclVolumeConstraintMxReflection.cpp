// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e050d0
namespace ns_cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData()
{
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData

// @f4 0x141e050e0
namespace ns_cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData()
{
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData

// @f4 0x141e050f0
namespace ns_cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData()
{
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData

// @f4 0x141e05100
namespace ns_cleanupLoadedObjecthclVolumeConstraintMxApplySingleData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplySingleData()
{
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintMxApplySingleData

// @f4 0x141e05150
namespace ns_cleanupLoadedObjecthclVolumeConstraintMx {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraintMx(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintMx

// @f4 0x141e05250
namespace ns_hclVolumeConstraintMx_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclVolumeConstraintMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx();
    virtual ~hclVolumeConstraintMx();
};

hclVolumeConstraintMx::hclVolumeConstraintMx()
{
    type = 17;
}
}   // namespace ns_hclVolumeConstraintMx_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e05290
namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection {
struct _141e05290_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e05290_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e05290_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e05290_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection

// @f4 0x141e05300
namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection_2 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclVolumeConstraintMxReflection(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection_2

// @f4 0x141e05360
namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection_3 {
struct _141e05360_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e05360_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e05360_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e05360_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection_3

// @f4 0x141e053d0
namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection_4 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclVolumeConstraintMxReflection_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclVolumeConstraintMxReflection_4

// @f4 0x141e05470
namespace ns_hclVolumeConstraintMx_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct ArrayOwner{unsigned char base[0x20];ArrayStorage d,c,b,a;void hclConstraintSet_dtor();void hclVolumeConstraintMx_dtor();};
void ArrayOwner::hclVolumeConstraintMx_dtor(){a.release(32);b.release(352);c.release(32);d.release(352);hclConstraintSet_dtor();}
}   // namespace ns_hclVolumeConstraintMx_dtor

// @f4 0x141e05590
namespace ns_hclVolumeConstraintMx_operator_delete {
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
void hclVolumeConstraintMx_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclVolumeConstraintMx_operator_delete

// @f4 0x141e055e0
namespace ns_hclVolumeConstraintMx_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    HavokAllocator* debugAllocator;
    HavokAllocator* solverAllocator;
    HavokAllocator* timerAllocator;
    HavokAllocator* heap;
};

struct hclVolumeConstraintMx
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    hclVolumeConstraintMx* hclVolumeConstraintMx_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclVolumeConstraintMx_dtor(hclVolumeConstraintMx* constraint);

hclVolumeConstraintMx* hclVolumeConstraintMx::hclVolumeConstraintMx_scalar_deleting_dtor(uint32_t flags)
{
    hclVolumeConstraintMx_dtor(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x60;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace ns_hclVolumeConstraintMx_scalar_deleting_dtor

// @f4 0x141e05640
namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplyBatchData_clearAndDeallocate {
class Allocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void hkArrayBase_hclVolumeConstraintMx_ApplyBatchData_clearAndDeallocate(ArrayStorage *array, Allocator *allocator)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        allocator->Free(array->data, (capacity & 0x3fffffff) * 0x160);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplyBatchData_clearAndDeallocate

// @f4 0x141e056a0
namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };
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
    void hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate

// @f4 0x141e05700
namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element
{
    unsigned char unknown000[0x160];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate(MemoryAllocator& allocator);

    Element* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate

// @f4 0x141e05760
namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
    void hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate

// @f4 0x141e05800
namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection {
struct _141e05800_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e05800_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e05800_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e05800_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection

// @f4 0x141e05870
namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_2 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_2

// @f4 0x141e058d0
namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_3 {
struct _141e058d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141e058d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141e058d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e058d0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_3

// @f4 0x141e05940
namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_4 {
struct EntryAllocator
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void FreeBlock(void* block, uint32_t bytes);
};

extern EntryAllocator hkContainerHeapAllocator_s_alloc;

struct EntryBuffer
{
    void* entries;
    uint32_t count;
    int32_t capacityFlags;

    void hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_2();
};

inline void FreeEntries(void* entries, uint32_t bytes)
{
    EntryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(entries, bytes);
}

void EntryBuffer::hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_2()
{
    const int32_t flags = capacityFlags;
    count = 0;
    if (flags >= 0)
    {
        const uint32_t capacity = flags & 0x3fffffffu;
        FreeEntries(entries, capacity * 32);
    }
    entries = 0;
    capacityFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintMxReflection_4

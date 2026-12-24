// Functions of Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e000b0
namespace ns_finishLoadedObjecthclSimClothDataLandscapeCollisionData {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataLandscapeCollisionData()
{
}
}   // namespace ns_finishLoadedObjecthclSimClothDataLandscapeCollisionData

// @f4 0x141e000c0
namespace ns_cleanupLoadedObjecthclSimClothDataLandscapeCollisionData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataLandscapeCollisionData()
{
}
}   // namespace ns_cleanupLoadedObjecthclSimClothDataLandscapeCollisionData

// @f4 0x141e000d0
namespace ns_finishLoadedObjecthclSimClothDataOverridableSimulationInfo {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataOverridableSimulationInfo()
{
}
}   // namespace ns_finishLoadedObjecthclSimClothDataOverridableSimulationInfo

// @f4 0x141e000e0
namespace ns_cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo()
{
}
}   // namespace ns_cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo

// @f4 0x141e000f0
namespace ns_finishLoadedObjecthclSimClothDataParticleData {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataParticleData()
{
}
}   // namespace ns_finishLoadedObjecthclSimClothDataParticleData

// @f4 0x141e00100
namespace ns_cleanupLoadedObjecthclSimClothDataParticleData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataParticleData()
{
}
}   // namespace ns_cleanupLoadedObjecthclSimClothDataParticleData

// @f4 0x141e00110
namespace ns_finishLoadedObjecthclSimClothDataCollidableTransformMap {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataCollidableTransformMap()
{
}
}   // namespace ns_finishLoadedObjecthclSimClothDataCollidableTransformMap

// @f4 0x141e00120
namespace ns_cleanupLoadedObjecthclSimClothDataCollidableTransformMap {
void hclSimClothData_CollidableTransformMap_dtor();

void cleanupLoadedObjecthclSimClothDataCollidableTransformMap(void)
{
    hclSimClothData_CollidableTransformMap_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthclSimClothDataCollidableTransformMap

// @f4 0x141e00130
namespace ns_cleanupLoadedObjecthclSimClothDataCollidablePinchingData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataCollidablePinchingData()
{
}
}   // namespace ns_cleanupLoadedObjecthclSimClothDataCollidablePinchingData

// @f4 0x141e00140
namespace ns_finishLoadedObjecthclSimClothDataTransferMotionData {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataTransferMotionData()
{
}
}   // namespace ns_finishLoadedObjecthclSimClothDataTransferMotionData

// @f4 0x141e00150
namespace ns_cleanupLoadedObjecthclSimClothDataTransferMotionData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataTransferMotionData()
{
}
}   // namespace ns_cleanupLoadedObjecthclSimClothDataTransferMotionData

// @f4 0x141e00160
namespace ns_finishLoadedObjecthclSimClothData {
uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclSimClothData_vftable[];

void finishLoadedObjecthclSimClothData(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 0x30) - 0x30) = reinterpret_cast<uintptr_t>(hclSimClothData_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 0x30));
    }
}
}   // namespace ns_finishLoadedObjecthclSimClothData

// @f4 0x141e00190
namespace ns_cleanupLoadedObjecthclSimClothData {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclSimClothData();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthclSimClothData()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimClothData

// @f4 0x141e001a0
namespace ns_getVtablehclSimClothData {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int value);

class hclSimClothData
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x28];
    uint8_t unknown030[0x150];
};

uint64_t getVtablehclSimClothData()
{
    hclSimClothData data;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(data.unknown030, 0);
    return *(uint64_t*)&data;
}
}   // namespace ns_getVtablehclSimClothData

// @f4 0x141e00300
namespace ns_hclSimClothData_ctor_hkFinishLoadedObjectFlag {
struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
};
extern void* hclSimClothData_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

Object* hclSimClothData_ctor(Object* apThis)
{
	apThis->pVtable = hclSimClothData_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->k30);
	return apThis;
}
}   // namespace ns_hclSimClothData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e00330
namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclConstraintSet_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_dtor

// @f4 0x141e00390
namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_dtor {
struct TargetArray {
    void* data;
    uint32_t unused;
    int32_t count;
};

struct AllocFunctor {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Release(void* block, uint32_t byteCount) = 0;
};

extern char hkContainerHeapAllocator_s_alloc[8];

void hkArray_hclSimClothPose_hkContainerHeapAllocator_dtor(TargetArray* array)
{
    int32_t count = array->count;
    array->unused = 0;

    if (count >= 0) {
        reinterpret_cast<AllocFunctor&>(hkContainerHeapAllocator_s_alloc).Release(array->data, ((uint32_t)count & 0x3fffffff) * 8);
        array->data = 0;
        array->count = (int32_t)0x80000000;
    } else {
        array->data = 0;
        array->count = (int32_t)0x80000000;
    }
}
}   // namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_dtor

// @f4 0x141e003f0
namespace ns_hkArray_dtor_hclSimClothDataReflection {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hclSimClothDataReflection();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_hclSimClothDataReflection()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 8u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclSimClothDataReflection

// @f4 0x141e00450
namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_dtor

// @f4 0x141e004f0
namespace ns_hclSimClothData_CollidableTransformMap_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hclSimClothData_CollidableTransformMap_dtor(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x40);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 4);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace ns_hclSimClothData_CollidableTransformMap_dtor

// @f4 0x141e005e0
namespace ns_hclSimClothData_CollidableTransformMap_operator_delete {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclSimClothData_CollidableTransformMap_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hclSimClothData_CollidableTransformMap_operator_delete

// @f4 0x141e00620
namespace ns_hclSimClothData_operator_delete {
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
void hclSimClothData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimClothData_operator_delete

// @f4 0x141e00670
namespace ns_hclSimClothData_CollidableTransformMap_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclSimClothData_CollidableTransformMap_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hclSimClothData_CollidableTransformMap_scalar_deleting_dtor(void* p, uint32_t flags) {
    hclSimClothData_CollidableTransformMap_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace ns_hclSimClothData_CollidableTransformMap_scalar_deleting_dtor

// @f4 0x141e006c0
namespace ns_hclSimClothData_scalar_deleting_dtor {
void hclSimClothData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimClothData(void* object, uint32_t flags) {
    hclSimClothData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 384 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimClothData_scalar_deleting_dtor

// @f4 0x141e00720
namespace ns_hkArrayBase_hclConstraintSet_clearAndDeallocate {
typedef void* Element;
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
    void hkArrayBase_hclConstraintSet_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclConstraintSet_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclConstraintSet_clearAndDeallocate

// @f4 0x141e00780
namespace ns_hkArrayBase_hclSimClothPose_clearAndDeallocate {
typedef void* Element;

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
    void hkArrayBase_hclSimClothPose_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclSimClothPose_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclSimClothPose_clearAndDeallocate

// @f4 0x141e007e0
namespace ns_hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate {
typedef void* Element;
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
    void hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate

// @f4 0x141e00840
namespace ns_hkArrayBase_hclSimClothData_ParticleData_clearAndDeallocate {
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayBase_hclSimClothData_ParticleData_clearAndDeallocate(ArrayStorage* array, MemoryAllocator* allocator)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
        allocator->BufferFree(array->entries, (capacityAndFlags & 0x3fffffff) * 16);

    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_hclSimClothData_ParticleData_clearAndDeallocate

// @f4 0x141e008e0
namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclConstraintSet_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e00940
namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothPose_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e009a0
namespace ns_hkArray_clearAndDeallocate_hclSimClothDataReflection {
// The engine's memory manager virtual table; Deallocate is its fifth slot.  src: reasoned name
struct MemoryManagerVtbl {
    void (*unknown00)();  // 0x00
    void (*unknown08)();  // 0x08
    void (*unknown10)();  // 0x10
    void (*unknown18)();  // 0x18
    void (*Deallocate)(void* self, void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];  // the memory manager object (its vtable pointer comes first)

// A heap block with its element count and a capacity whose top bit marks an owned block.  src: reasoned name
struct Buffer {
    void* data;        // 0x00
    int32_t count;     // 0x08
    int32_t capacity;  // 0x0c
};

// Releases the block when the capacity says it is owned.  src: reasoned name
void Buffer_Clear(Buffer* self)
{
    self->count = 0;
    if (self->capacity >= 0) {
        uint32_t elements = (uint32_t)self->capacity & 0x3fffffff;
        (*(MemoryManagerVtbl**)hkContainerHeapAllocator_s_alloc)->Deallocate(hkContainerHeapAllocator_s_alloc, self->data, elements * 8);
        self->data = NULL;
        self->capacity = (int32_t)0x80000000u;
        return;
    }
    self->data = NULL;
    self->capacity = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclSimClothDataReflection

// @f4 0x141e00a00
namespace ns_hkArray_clearAndDeallocate_hclSimClothDataReflection_2 {
struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline Allocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// An array of 16-byte items.
struct Array
{
    void hkArray_clearAndDeallocate_hclSimClothDataReflection();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and frees its storage.
void Array::hkArray_clearAndDeallocate_hclSimClothDataReflection()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 16);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclSimClothDataReflection_2

// @f4 0x142b0dd80
namespace ns_init_hclSimClothDataClass {
extern unsigned char hclSimClothDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclSimClothDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataClass()
{
    hkClass_ctor(hclSimClothDataClass, "hclSimClothData", hkReferencedObjectClass_2, 384, 0, 0, 0, 0, hclSimClothDataClass_Members, 24, 0, 0, 0, 11);
}
}   // namespace ns_init_hclSimClothDataClass

// @f4 0x142b0ddf0
namespace ns_init_hclSimClothDataCollidablePinchingDataClass {
extern unsigned char hclSimClothData_CollidablePinchingDataClass_Members[];
extern unsigned char hclSimClothDataCollidablePinchingDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataCollidablePinchingDataClass()
{
    hkClass_ctor(hclSimClothDataCollidablePinchingDataClass, "hclSimClothDataCollidablePinchingData", 0, 8, 0, 0, 0, 0, hclSimClothData_CollidablePinchingDataClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hclSimClothDataCollidablePinchingDataClass

// @f4 0x142b0de60
namespace ns_init_hclSimClothDataCollidableTransformMapClass {
extern unsigned char hclSimClothData_CollidableTransformMapClass_Members[];
extern unsigned char hclSimClothDataCollidableTransformMap_Default[];
extern unsigned char hclSimClothDataCollidableTransformMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclSimClothDataCollidableTransformMapClass()
{
    hkClass_ctor(hclSimClothDataCollidableTransformMapClass, "hclSimClothDataCollidableTransformMap", 0, 40, 0, 0, 0, 0, hclSimClothData_CollidableTransformMapClass_Members, 3, hclSimClothDataCollidableTransformMap_Default, 0, 0, 0);
}
}   // namespace ns_init_hclSimClothDataCollidableTransformMapClass

// @f4 0x142b0ded0
namespace ns_init_hclSimClothDataLandscapeCollisionDataClass {
extern unsigned char hclSimClothData_LandscapeCollisionDataClass_Members[];
extern unsigned char hclSimClothDataLandscapeCollisionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothDataLandscapeCollisionDataClass()
{
    hkClass_ctor(hclSimClothDataLandscapeCollisionDataClass, "hclSimClothDataLandscapeCollisionData", 0, 20, 0, 0, 0, 0, hclSimClothData_LandscapeCollisionDataClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclSimClothDataLandscapeCollisionDataClass

// @f4 0x142b0df30
namespace ns_init_hclSimClothDataOverridableSimulationInfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

extern hkClass hclSimClothDataOverridableSimulationInfoClass;
extern const hkClassMember hclSimClothData_OverridableSimulationInfoClass_Members[];

void init_hclSimClothDataOverridableSimulationInfoClass()
{
    hkClass_ctor(&hclSimClothDataOverridableSimulationInfoClass, "hclSimClothDataOverridableSimulationInfo", 0, 0x20,
        0, 0, 0, 0, hclSimClothData_OverridableSimulationInfoClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hclSimClothDataOverridableSimulationInfoClass

// @f4 0x142b0dfa0
namespace ns_init_hclSimClothDataParticleDataClass {
extern unsigned char hclSimClothData_ParticleDataClass_Members[];
extern unsigned char hclSimClothDataParticleDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataParticleDataClass()
{
    hkClass_ctor(hclSimClothDataParticleDataClass, "hclSimClothDataParticleData", 0, 16, 0, 0, 0, 0, hclSimClothData_ParticleDataClass_Members, 4, 0, 0, 0, 2);
}
}   // namespace ns_init_hclSimClothDataParticleDataClass

// @f4 0x142b0e010
namespace ns_init_hclSimClothDataTransferMotionDataClass {
extern unsigned char hclSimClothData_TransferMotionDataClass_Members[];
extern unsigned char hclSimClothDataTransferMotionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothDataTransferMotionDataClass()
{
    hkClass_ctor(hclSimClothDataTransferMotionDataClass, "hclSimClothDataTransferMotionData", 0, 48, 0, 0, 0, 0, hclSimClothData_TransferMotionDataClass_Members, 12, 0, 0, 0, 0);
}
}   // namespace ns_init_hclSimClothDataTransferMotionDataClass

// @f4 0x142b0e070
namespace ns_init_hclSimClothDataTypeInfo {
struct hkClass;

// Registration record of one serializable Havok type.
struct TypeRegistration
{
    const char* name;
    const char* finishName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    const hkClass* typeClass;             // 0x20
    uint64_t size;                        // 0x28
};

extern TypeRegistration hclSimClothDataTypeInfo;

const hkClass* getVtablehclSimClothData();
void finishLoadedObjecthclSimClothData(void* object);
void cleanupLoadedObjecthclSimClothData(void* object);

// Static initializer: fills in the hclSimClothData type registration.
void init_hclSimClothDataTypeInfo()
{
    const hkClass* typeClass = getVtablehclSimClothData();
    hclSimClothDataTypeInfo.name = "hclSimClothData";
    hclSimClothDataTypeInfo.finishName = "!hclSimClothData";
    hclSimClothDataTypeInfo.finishLoaded = finishLoadedObjecthclSimClothData;
    hclSimClothDataTypeInfo.cleanupLoaded = cleanupLoadedObjecthclSimClothData;
    hclSimClothDataTypeInfo.typeClass = typeClass;
    hclSimClothDataTypeInfo.size = 0x180;
}
}   // namespace ns_init_hclSimClothDataTypeInfo

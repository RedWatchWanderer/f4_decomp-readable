// Functions of Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x141738080
namespace ns_hkbnpRagdollInterface_cacheRigidBodyHandles {
// src: PC_PDB_2019 0x141738080

class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Enum m_enum;
    inline hkResult() {}
    inline hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hkContainerHeapAllocator {};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void func1();
    virtual void func2();
    virtual void deleteThisReferencedObject() const;

    union
    {
        struct
        {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        mutable volatile long m_sizeAndCount;
    };

    inline void addReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_sizeAndCount, newVal, oldVal) != oldVal);
        }
    }

    inline void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;

    inline hkRefPtr() : m_pntr(nullptr) {}
    inline hkRefPtr(T* p) : m_pntr(p)
    {
        if (p) p->addReference();
    }
    inline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = nullptr;
    }

    inline hkRefPtr& operator=(T* p)
    {
        if (p) p->addReference();
        if (m_pntr) m_pntr->removeReference();
        m_pntr = p;
        return *this;
    }

    inline hkRefPtr& operator=(const hkRefPtr& other)
    {
        return *this = other.m_pntr;
    }

    inline T* operator->() const { return m_pntr; }
    inline operator T*() const { return m_pntr; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline int getSize() const { return m_size; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i)
        {
            data[i].~T();
        }
        m_size = 0;
    }

    __forceinline void reserve(int numElements)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < numElements)
        {
            int newCap = 2 * cap;
            int numToReserve = (numElements < newCap) ? newCap : numElements;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, numToReserve, sizeof(T));
        }
    }

    __forceinline T& expandOne()
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (static_cast<void*>(m_data + m_size)) T();
        return m_data[m_size++];
    }
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;

    inline hknpBodyId() {}
    inline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    void* m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpWorld;

class hknpPhysicsSystem
{
public:
    virtual ~hknpPhysicsSystem();
    void* m_data1;
    void* m_data2;
    const hknpWorld* m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<int> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    const hkaSkeleton* m_skeleton;
    hkArray<int> m_boneToBodyMap;

    inline hknpBodyId getBodyOfBone(int boneIdx) const
    {
        int bodyIdx = m_boneToBodyMap.m_data[boneIdx];
        if (bodyIdx != -1)
        {
            return m_bodyIds.m_data[bodyIdx];
        }
        return hknpBodyId(0x7fffffff);
    }
};

template <typename T>
struct hkbnpRefCountedId : public hkReferencedObject
{
    T m_id;
};

class hkbnpPhysicsInterface
{
public:
    hkbnpRefCountedId<hknpBodyId>* createHandle(hknpBodyId bodyId) const;
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    void* m_pad;
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
protected:
    void cacheRigidBodyHandles();

public:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    char m_disabledRigidBodies[24];
    bool m_addedToWorld;
};

void hkbnpRagdollInterface::cacheRigidBodyHandles()
{
    m_rigidBodyHandles.clear();

    m_rigidBodyHandles.reserve(m_ragdoll->m_skeleton->m_bones.m_size);

    for (int i = 0; i < m_ragdoll->m_skeleton->m_bones.m_size; ++i)
    {
        int bodyIdx = m_ragdoll->m_boneToBodyMap.m_data[i];
        hknpBodyId arg = (bodyIdx != -1) ? m_ragdoll->m_bodyIds.m_data[bodyIdx] : hknpBodyId(0x7fffffff);
        m_rigidBodyHandles.expandOne() = m_physicsInterface->createHandle(arg);
    }
}
}   // namespace ns_hkbnpRagdollInterface_cacheRigidBodyHandles

// @f4 0x141738290
namespace ns_hkbnpRagdollInterface_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
};

extern unsigned char hkbnpRagdollInterface_vftable[];

Object* hkbnpRagdollInterface_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbnpRagdollInterface_vftable;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace ns_hkbnpRagdollInterface_ctor_void

// @f4 0x1417382f0
namespace ns_hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    int m50; // +0x50
};

extern unsigned char hkbnpRagdollInterface_vftable[];

Object* hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbnpRagdollInterface_vftable;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x80000000;
    (&apArg1->m50)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag

// @f4 0x141738340
namespace ns_hkPointerMap_LoadCast_hkbnpRagdollInterface {
// src: PC_PDB_2019 0x141738340  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_LoadCast_hkbnpRagdollInterface
{
    hkPointerMap_LoadCast_hkbnpRagdollInterface();
};

hkPointerMap_LoadCast_hkbnpRagdollInterface::hkPointerMap_LoadCast_hkbnpRagdollInterface()
{
}
}   // namespace ns_hkPointerMap_LoadCast_hkbnpRagdollInterface

// @f4 0x141738350
namespace ns_hkPointerMap_StoreCast_hkbnpRagdollInterface {
// src: PC_PDB_2019 0x141738350  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape*>(hknpShape* t)
struct hkPointerMap_StoreCast_hkbnpRagdollInterface
{
    hkPointerMap_StoreCast_hkbnpRagdollInterface();
};

hkPointerMap_StoreCast_hkbnpRagdollInterface::hkPointerMap_StoreCast_hkbnpRagdollInterface()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkbnpRagdollInterface

// @f4 0x141738360
namespace ns_hkPointerMap_StoreCast_hkbnpRagdollInterface_2 {
// src: PC_PDB_2019 0x141738360  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_StoreCast_hkbnpRagdollInterface_2
{
    hkPointerMap_StoreCast_hkbnpRagdollInterface_2();
};

hkPointerMap_StoreCast_hkbnpRagdollInterface_2::hkPointerMap_StoreCast_hkbnpRagdollInterface_2()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkbnpRagdollInterface_2

// @f4 0x141738370
namespace ns_hkMemoryAllocator_bufAlloc_hkReferencedObject {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkReferencedObject(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkReferencedObject

// @f4 0x141738470
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface {
// hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface

// @f4 0x1417386a0
namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkLocalFrame_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_dtor

// @f4 0x141738700
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141738700)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_dtor

// @f4 0x141738760
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_hkbnpRagdollInterface {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141738760
template <>
hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_hkbnpRagdollInterface

// @f4 0x141738860
namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_dtor

// @f4 0x141738890
namespace ns_hkRefPtr_hkbnpPhysicsInterface_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbnpPhysicsInterface_dtor

// @f4 0x1417388f0
namespace ns_hkRefPtr_hknpRagdollData_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpRagdollData_dtor

// @f4 0x141738950
namespace ns_hkbnpRagdollInterface_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRagdollInterface_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbnpRagdollInterface_operator_new

// @f4 0x141738980
namespace ns_hknpRagdoll_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpRagdoll_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpRagdoll_operator_new

// @f4 0x1417389c0
namespace ns_hkbnpRagdollInterface_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbnpRagdollInterface_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbnpRagdollInterface_operator_delete

// @f4 0x141738a10
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141738a10
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_operator_assign

// @f4 0x141738ac0
namespace ns_hkRefPtr_hkbnpPhysicsInterface_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141738ac0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbnpPhysicsInterface_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbnpPhysicsInterface_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbnpPhysicsInterface_operator_assign

// @f4 0x141738bc0
namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_hkbnpRagdollInterface {
// src: PC_PDB_2019 0x141738bc0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_hkbnpRagdollInterface

// @f4 0x141738c30
namespace ns_hkbnpRagdollInterface_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollInterface_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbnpRagdollInterface_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollInterface_scalar_deleting_dtor

// @f4 0x141738cc0
namespace ns_hkArrayBase_hkLocalFrame_clearAndDeallocate {
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void hkArrayBase_hkLocalFrame_clearAndDeallocate(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::hkArrayBase_hkLocalFrame_clearAndDeallocate(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkLocalFrame_clearAndDeallocate

// @f4 0x141738d20
namespace ns_hkArrayBase_hkReferencedObject_clearAndDeallocate {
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
    void hkArrayBase_hkReferencedObject_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkReferencedObject_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkReferencedObject_clearAndDeallocate

// @f4 0x141738d80
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_hkbnpRagdollInterface {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator&) (0x1414d6920); the declarations below are named after that copy's types.

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hknpAction : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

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

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hknpAction>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_hkbnpRagdollInterface

// @f4 0x141738e50
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_expandOne {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_hkRefPtr_hkReferencedObject_expandOne(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_expandOne

// @f4 0x141738eb0
namespace ns_hkArrayBase_hkLocalFrame_pushBack_hkbnpRagdollInterface {
// Havok hkArray storage: element pointer, element count, and capacity with its flags.
// src: reasoned name (Havok hkArray layout; capacityAndFlags & 0x3FFFFFFF is the capacity)
struct hkArrayStorage {
    uint64_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IArrayAllocator;

void hkArrayUtil_reserveMore(IArrayAllocator* allocator, hkArrayStorage* array, uint32_t itemSize);

static void CopyItem(void* destination, const void* source, int size)
{
    memcpy(destination, source, size);
}

// Appends one element, growing the storage when it is full.
// src: reasoned name (Havok hkArray push-back idiom)
void hkArrayPushBack(hkArrayStorage* array, IArrayAllocator* allocator, const uint64_t* item)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, 8);
    CopyItem(&array->data[array->size], item, 8);
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkLocalFrame_pushBack_hkbnpRagdollInterface

// @f4 0x141738f00
namespace ns_hkArrayBase_hkReferencedObject_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkReferencedObject_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkReferencedObject_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkReferencedObject_pushBack

// @f4 0x141738f50
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hkbnpRagdollInterface {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hkbnpRagdollInterface(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hkbnpRagdollInterface

// @f4 0x141738fa0
namespace ns_hkArrayBase_hkReferencedObject_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkReferencedObject_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkReferencedObject_reserveExactly

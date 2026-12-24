// Functions of Havok/behavior/behavior/character/hkbCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141881040
namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_pushBack

// @f4 0x1418810a0
namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_pushBack

// @f4 0x141881130
namespace ns_hkRefPtr_hkbCharacterControllerDriver_setAndDontIncrementRefCount {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero when untracked
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// A holder of one reference-counted pointer at +0.  src: inferred from the
// store to [rcx] and the release of the previously held pointee.
class RefHolder {
public:
    RefCountedObject* ptr;   // +0x00
};

// Drops the reference held by the old pointee, if any, and installs `value`
// in the holder.  src: reasoned name (RefHolder pointer assignment that releases the previous reference)
void AssignRefCountedPtr(RefHolder* self, RefCountedObject* value)
{
    RefCountedObject* old = self->ptr;
    if (old && old != value && old->refCount.memSizeAndFlags != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = old->refCount.value;
            newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&old->refCount.value,
                                             (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            old->Destroy();
    }
    self->ptr = value;
}
}   // namespace ns_hkRefPtr_hkbCharacterControllerDriver_setAndDontIncrementRefCount

// @f4 0x1418811a0
namespace ns_hkRefPtr_hkbDockingDriver_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbDockingDriver_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbDockingDriver_setAndDontIncrementRefCount

// @f4 0x141881210
namespace ns_hkRefPtr_hkbFootIkDriver_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbFootIkDriver_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriver_setAndDontIncrementRefCount

// @f4 0x141881280
namespace ns_hkRefPtr_hkbHandIkDriver_setAndDontIncrementRefCount {
// Object whose control word at +8 packs a 16-bit count and a 16-bit flag.
struct RefObject {
    void** vtable;
    uint16_t refCount;
    uint16_t flag;
};

struct SmartPointer {
    RefObject* ptr;
};

void hkRefPtr_hkbHandIkDriver_setAndDontIncrementRefCount(SmartPointer* self, RefObject* value) {
    RefObject* old = self->ptr;
    if (old != nullptr && old != value && old->flag != 0) {
        uint32_t expected, desired;
        for (;;) {
            expected = *(uint32_t*)&old->refCount;
            desired = expected ^ (((expected - 1) ^ expected) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&old->refCount,
                                            (long)desired, (long)expected) == (long)expected)
                break;
        }
        if ((uint16_t)desired == 0) {
            typedef void (__fastcall* ReleaseFn)(RefObject*);
            ((ReleaseFn)old->vtable[3])(old);
        }
    }
    self->ptr = value;
}
}   // namespace ns_hkRefPtr_hkbHandIkDriver_setAndDontIncrementRefCount

// @f4 0x1418812f0
namespace ns_hkRefPtr_hkbRagdollDriver_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbRagdollDriver_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbRagdollDriver_setAndDontIncrementRefCount

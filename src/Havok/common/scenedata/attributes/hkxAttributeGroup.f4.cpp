// Functions of Havok/common/scenedata/attributes/hkxAttributeGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a99930
namespace ns_hkxAttributeGroup_getQuaternionValue {
// src: PC_PDB_2019 0x141a99930 (hkxAttributeGroup::getQuaternionValue, Havok/Common/SceneData/Attributes/hkxAttributeGroup.cpp)
// Looks up an animated quaternion attribute by name and copies its first key into quaternionOut;
// warns (when asked to) and fails if the group has no such attribute.

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int e) : m_enum(e) {}

    int m_enum;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void load4(const float* p) { m_quad = _mm_loadu_ps(p); }

    __m128 m_quad;
};

// src: Havok (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

// src: Havok (hkxAnimatedQuaternion: hkReferencedObject header, then hkArray<hkReal> m_quaternions)
class hkxAnimatedQuaternion
{
public:
    void* m_vtable;              // 00
    int m_memSizeAndRefCount;    // 08
    float* m_quaternions;        // 10 hkArray<hkReal>::m_data
};

// src: Havok (hkOstream)
class hkOstream
{
public:
    virtual ~hkOstream();

    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkStringPtr& str);

    int m_memSizeAndRefCount;   // 08 hkReferencedObject
    void* m_writer;             // 10 hkRefPtr<hkStreamWriter>
};

// src: Havok (hkErrStream)
class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

// hkError::messageWarning (src: Havok HK_WARN), not bound in the shared symbol map.
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (hkxAttributeGroup)
struct hkxAttributeGroup
{
    hkResult getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const;

    hkStringPtr m_name;         // 00
};

// hkxAttributeGroup::findQuaternionAttributeByName (src: Havok), not bound in the shared symbol map.
const hkxAnimatedQuaternion* hkxAttributeGroup_findQuaternionAttributeByName(const hkxAttributeGroup* group, const char* name);

hkResult hkxAttributeGroup::getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const
{
    const hkxAnimatedQuaternion* q = hkxAttributeGroup_findQuaternionAttributeByName(this, name);
    if (q)
    {
        quaternionOut.m_vec.load4(q->m_quaternions);
        return hkResult(0);
    }

    if (warnIfNotFound)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Quaternion attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\hkxAttributeGroup.cpp", 176);
    }
    return hkResult(1);
}
}   // namespace ns_hkxAttributeGroup_getQuaternionValue

// @f4 0x141a99f30
namespace ns_hkArrayUtil_constructWithArray_hkxAttribute {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);
    const char* m_stringAndFlag;
};

class hkRefVariant
{
public:
    hkRefVariant(const hkRefVariant& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }
    hkReferencedObject* m_pntr;
};

struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};

struct hkTrait { template <int N> struct TraitBool {}; };

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141a99f30
template <>
void hkArrayUtil::constructWithArray<hkxAttribute>(hkxAttribute* t, int n, const hkxAttribute* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkxAttribute(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkxAttribute

// @f4 0x141a9a0b0
namespace ns_hkArrayBase_hkxAttribute_setSize {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a9a0b0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

struct hkxAttribute
{
    hkxAttribute();

    hkStringPtr  m_name;
    hkRefVariant m_value;
};

template void hkArrayBase<hkxAttribute>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkxAttribute_setSize

// @f4 0x141a9a1c0
namespace ns_hkArrayBase_hkxAttribute_spliceInto {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

    // Replaces numdel elements at index with numtoinsert copies from p.
    // src: PC_PDB_2019 0x141a9a1c0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert - numdel;
        const int numtomove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        destruct(m_data + index, numdel);
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numtomove * int(sizeof(T)));
        constructWithArray(m_data + index, numtoinsert, p);
        m_size = newsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkxAttribute>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const hkxAttribute* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkxAttribute_spliceInto

// @f4 0x141a9a3b0
namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize {
extern "C" long __cdecl _InterlockedCompareExchange(long* dest, long exchange, long comparand);

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void virtualSlot1();
    virtual void virtualSlot2();
    virtual void virtualSlot3();

    void removeReference()
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord - 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_word), newWord, oldWord) == oldWord)
            {
                if (static_cast<short>(newWord & 0xffffu) == 0)
                {
                    virtualSlot3();
                }
                break;
            }
        }
    }

private:
    union
    {
        struct
        {
            unsigned short m_refCount;
            unsigned short m_flags;
        };
        unsigned int m_word;
    };
};

struct hkxAttribute
{
    hkStringPtr m_name;
    hkReferencedObject* m_value;

    hkxAttribute();

    ~hkxAttribute()
    {
        hkReferencedObject** value = &m_value;
        if (*value)
        {
            (*value)->removeReference();
        }
        *value = 0;
    }
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141a9a3b0
template <>
void hkArray<hkxAttribute, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int newCapacity = (size < capacity * 2) ? capacity * 2 : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkxAttribute));
    }
    {
        hkxAttribute* first = m_data + size;
        for (int index = m_size - size - 1; index >= 0; --index)
        {
            first[index].~hkxAttribute();
        }
    }
    {
        int count = size - m_size;
        hkxAttribute* dest = m_data + m_size;
        for (int i = 0; i < count; ++i)
        {
            new (dest + i) hkxAttribute();
        }
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize

// Functions of Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <cstddef>
#include <new>

// @f4 0x141f61010
namespace ns_hkMultipleVertexBuffer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkMeshVertexBuffer : public hkReferencedObject {};
class hkMultipleVertexBuffer : public hkMeshVertexBuffer {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141f61010 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkMultipleVertexBuffer::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkMultipleVertexBuffer_operator_delete

// @f4 0x141f61060
namespace ns_hkArray_operator_assign_hkMultipleVertexBuffer {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkMultipleVertexBuffer
{
struct ElementInfo
{
    unsigned short m_offset;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141f61060
template <>
hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>&
hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkMultipleVertexBuffer::ElementInfo)));
    }

    const hkMultipleVertexBuffer::ElementInfo* source = a.m_data;
    hkMultipleVertexBuffer::ElementInfo* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkMultipleVertexBuffer::ElementInfo* source2 = a.m_data + minSize;
    hkMultipleVertexBuffer::ElementInfo* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkMultipleVertexBuffer::ElementInfo* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkMultipleVertexBuffer

// @f4 0x141f61140
namespace ns_hkArray_operator_assign_hkMultipleVertexBuffer_2 {
typedef uint8_t hkUint8;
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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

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

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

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

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x141f61140
    hkArray& operator=(const hkArray& a)
    {
        const int oldSize = this->m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        this->_reserve(Allocator::get(this), newSize);
        hkArrayBase<T>::destruct(this->m_data + newSize, oldSize - newSize);
        hkArrayBase<T>::copy(this->m_data, a.m_data, copiedSize);
        hkArrayBase<T>::constructWithArray(this->m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        this->m_size = newSize;
        return *this;
    }
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

class hkHalf
{
public:
    short m_value;
};

class hkUFloat8
{
public:
    hkUint8 m_value;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};
class hkMeshVertexBuffer : public hkReferencedObject
{
};

class hkMultipleVertexBuffer
{
public:
    struct LockedVertices;

    struct VertexBufferInfo
    {
        VertexBufferInfo& operator=(const VertexBufferInfo& other);

        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        LockedVertices* m_lockedVertices;
        hkBool m_isLocked;
    };
};

template hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>& hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::operator=(const hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_operator_assign_hkMultipleVertexBuffer_2

// @f4 0x141f612e0
namespace ns_hkRefPtr_hkMemoryMeshVertexBuffer_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f612e0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkMemoryMeshVertexBuffer_operator_assign

// @f4 0x141f61370
namespace ns_hkRefPtr_hkMeshVertexBuffer_operator_assign_hkRefPtr_hkMeshVertexBuffer {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f61370)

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

    void hkRefPtr_hkMeshVertexBuffer_operator_assign(const hkRefPtr& rp) {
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
    a->hkRefPtr_hkMeshVertexBuffer_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkMeshVertexBuffer_operator_assign_hkRefPtr_hkMeshVertexBuffer

// @f4 0x141f61410
namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_operator_assign {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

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

struct hkBool
{
    char m_bool;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    struct LockedVertices;
};

class hkMultipleVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        VertexBufferInfo& operator=(const VertexBufferInfo& __that);

        hkRefPtr<hkMeshVertexBuffer>        m_vertexBuffer;
        hkMeshVertexBuffer::LockedVertices* m_lockedVertices;
        hkBool                              m_isLocked;
    };
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x141f61410
hkMultipleVertexBuffer::VertexBufferInfo& hkMultipleVertexBuffer::VertexBufferInfo::operator=(const VertexBufferInfo& __that)
{
    m_vertexBuffer = __that.m_vertexBuffer;
    m_lockedVertices = __that.m_lockedVertices;
    m_isLocked = __that.m_isLocked;
    return *this;
}
}   // namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_operator_assign

// @f4 0x141f61520
namespace ns_hkMultipleVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMultipleVertexBuffer_dtor(void* self);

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
    hkMultipleVertexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x160 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMultipleVertexBuffer_scalar_deleting_dtor

// @f4 0x141f61580
namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_clearAndDeallocate {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

class hkMultipleVertexBuffer {
public:
    // Where one vertex element of the combined buffer lives.
    struct ElementInfo {
        uint8_t m_vertexBufferIndex;
        uint8_t m_elementIndex;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: PC_PDB_2019 0x141f61580
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_clearAndDeallocate

// @f4 0x141f615e0
namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_clearAndDeallocate {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkMultipleVertexBuffer_LockedElement_clearAndDeallocate(Object2* buffer, Object* allocator)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 7;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_clearAndDeallocate

// @f4 0x141f61640
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    // Low 16 bits: reference count; high 16 bits: memory size (0 = not reference counted).
    union RefWord {
        uint32_t raw;
        struct {
            uint32_t count : 16;
            uint32_t memSize : 16;
        } bits;
    };

    virtual ~hkReferencedObject();
    virtual void firstVirtualFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const {
        if (m_parts.m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                RefWord word;
                word.raw = m_memSizeAndRefCount;
                oldValue = static_cast<long>(word.raw);
                word.bits.count = word.bits.count - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount)), newValue,
                                                 oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        } m_parts;
    };
};

template <class T> class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMeshVertexBuffer : public hkReferencedObject {};

class hkMultipleVertexBuffer {
public:
    struct LockedVertices;

    struct VertexBufferInfo {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer; // +0x00
        LockedVertices* m_lockedVertices;            // +0x08
        bool m_isLocked;                             // +0x10
    };
};

template <class T> class hkArrayBase {
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

// Destroys every element, frees the buffer unless it is not owned, and leaves the array empty.
template <>
void hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
// src: PC_PDB_2019 0x141f61640
{
    hkMultipleVertexBuffer::VertexBufferInfo* items = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        items[i].~VertexBufferInfo();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        int numBytes = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkMultipleVertexBuffer::VertexBufferInfo));
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_clearAndDeallocate

// @f4 0x141f61710
namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_expandOne {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x141f61710
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMultipleVertexBuffer {
struct ElementInfo
{
    uint16_t unk00;
};
}

template hkMultipleVertexBuffer::ElementInfo& hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_expandOne

// @f4 0x141f61760
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_expandOne {
// Grow a hkArrayBase by one element and hand back a reference to the new slot. The storage is
// widened first, through the caller's allocator, when the element count has reached the capacity
// stored in the low 30 bits of the capacity-and-flags word. The fresh slot is cleared through the
// members that carry a zero-initialisation convention; the plain pointer members keep whatever the
// allocator returned. The count is published as the slot is handed out, so the caller sees the
// array as one element longer than it was.
// src: PC_PDB_2019 0x141f61760

class hkMemoryAllocator {
public:
    void* vtbl;
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& arAllocator, void* pArray, int iElementSize);
};

class hkMeshVertexBuffer;

template<class T>
class hkRefPtr {
public:
    T* m_pRef;
};

class hkBool {
public:
    char m_bool;
};

template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMultipleVertexBuffer {
public:
    struct VertexBufferInfo {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        void* m_lockedVertices;
        hkBool m_isLocked;
    };
};

extern "C" hkMultipleVertexBuffer::VertexBufferInfo& hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_expandOne(hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>* pArray, hkMemoryAllocator& arAlloc) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(arAlloc, pArray, 24);
    }

    hkMultipleVertexBuffer::VertexBufferInfo* pItem = &pArray->m_data[pArray->m_size];
    if (pItem) {
        pItem->m_vertexBuffer.m_pRef = NULL;
        pItem->m_isLocked.m_bool = 0;
    }

    return pArray->m_data[pArray->m_size++];
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_expandOne

// @f4 0x141f617d0
namespace ns_hkMultipleVertexBuffer_less {
struct Entry { unsigned char key, index; };

int hkMultipleVertexBuffer_less(const Entry* left, const Entry* right)
{
    return left->key != right->key ? left->key < right->key : left->index < right->index;
}
}   // namespace ns_hkMultipleVertexBuffer_less

// @f4 0x141f617f0
namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_reserve {
struct HashSlot_141f617f0
{
    uint32_t value;
};

struct HashTable_141f617f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141f617f0* slot, void* key, HashTable_141f617f0* table, int capacity, int mode);

HashSlot_141f617f0* hkArrayBase_hkMultipleVertexBuffer_ElementInfo_reserve(HashTable_141f617f0* table, HashSlot_141f617f0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_reserve

// @f4 0x141f61840
namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_reserve {
struct HashSlot_141f617f0;
struct HashTable_141f617f0;

struct HashSlot_141f61840
{
    uint32_t value;
};

struct HashTable_141f61840
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f617f0*,void*,HashTable_141f617f0*,int,int);

HashSlot_141f61840* hkArrayBase_hkMultipleVertexBuffer_LockedElement_reserve(HashTable_141f61840* table, HashSlot_141f61840* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f617f0*)slot, key, (HashTable_141f617f0*)table, capacity, 7);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_reserve

// @f4 0x141f61890
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_reserve {
struct HashSlot_141f617f0;
struct HashTable_141f617f0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f617f0*,void*,HashTable_141f617f0*,int,int);

HashSlot* hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f617f0*)slot, key, (HashTable_141f617f0*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_reserve

// @f4 0x141f618e0
namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[7];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f618e0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_LockedElement_setSize

// @f4 0x141f61970
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_clear {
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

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

    // Destroys the elements.
    // src: PC_PDB_2019 0x141f61970
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141f61970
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

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    struct LockedVertices;
};

class hkMultipleVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer>        m_vertexBuffer;
        hkMeshVertexBuffer::LockedVertices* m_lockedVertices;
        hkBool                              m_isLocked;
    };
};

template void hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::clear();
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_clear

// @f4 0x141f61a20
namespace ns_hkArray_clearAndDeallocate_hkMultipleVertexBuffer {
// src: PC_PDB_2019 0x141f61a20
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkMultipleVertexBuffer
{
	class ElementInfo;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141f61a20
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141f61a20
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkMultipleVertexBuffer

// @f4 0x141f61a80
namespace ns_hkArray_clearAndDeallocate_hkMultipleVertexBuffer_2 {
// src: PC_PDB_2019 0x141f61a80
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_pad[7];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f61a80
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkMultipleVertexBuffer_2

// @f4 0x141f61ae0
namespace ns_hkArray_clearAndDeallocate_hkMultipleVertexBuffer_3 {
// src: PC_PDB_2019 0x141f61ae0
class Referenced
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

class hknpConstraintCinfo
{
public:
	Referenced* m_pntr;
	char m_pad[16];

	~hknpConstraintCinfo()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
		m_pntr = 0;
	}
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkMultipleVertexBuffer_3

// @f4 0x141f61be0
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_copy {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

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

struct hkBool
{
    char m_bool;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    struct LockedVertices;
};

class hkMultipleVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        VertexBufferInfo& operator=(const VertexBufferInfo& __that);

        hkRefPtr<hkMeshVertexBuffer>        m_vertexBuffer;
        hkMeshVertexBuffer::LockedVertices* m_lockedVertices;
        hkBool                              m_isLocked;
    };
};

// The member-wise copy assignment (implicit in Havok's source).
inline hkMultipleVertexBuffer::VertexBufferInfo& hkMultipleVertexBuffer::VertexBufferInfo::operator=(const VertexBufferInfo& __that)
{
    m_vertexBuffer = __that.m_vertexBuffer;
    m_lockedVertices = __that.m_lockedVertices;
    m_isLocked = __that.m_isLocked;
    return *this;
}

template<typename T>
class hkArrayBase
{
public:
    // Assigns n elements from src to dst.
    // src: PC_PDB_2019 0x141f61be0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::copy(
    hkMultipleVertexBuffer::VertexBufferInfo* dst, const hkMultipleVertexBuffer::VertexBufferInfo* src, int n);
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_copy

// @f4 0x141f61cb0
namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_copyFromArray {
// Havok: copies another array into this one (element type without trivial copy).

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (class name)
struct hkResult {
    hkResult() {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
namespace hkTrait {
    // src: Havok (class name)
    template <bool VALUE>
    struct TraitBool {
    };
}

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);

    // src: Havok
    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    // src: Havok
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i) {
            new (t + i) T(tcopy[i]);
        }
    }
};

// src: Havok (class name)
template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: Havok
    void reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>);

public:
    T* m_data;               // src: Havok
    int m_size;              // src: Havok
    int m_capacityAndFlags;  // src: Havok
};

// src: Havok (class name)
class hkMultipleVertexBuffer {
public:
    // src: Havok (class name)
    struct ElementInfo {
        uint8_t m_vertexBufferIndex;  // src: Havok
        uint8_t m_elementIndex;       // src: Havok
    };
};

// src: PC_PDB_2019 0x141f61cb0
template <typename T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<false>)
{
    const int oldSize = m_size;
    const int newSize = a.getSize();
    const int copiedSize = newSize > oldSize ? oldSize : newSize;

    reserve(alloc, newSize);
    hkArrayUtil::copy(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
    m_size = newSize;
    return *this;
}

template hkArrayBase<hkMultipleVertexBuffer::ElementInfo>& hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::copyFromArray(
    hkMemoryAllocator& alloc, const hkArrayBase<hkMultipleVertexBuffer::ElementInfo>& a, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_ElementInfo_copyFromArray

// @f4 0x141f61d90
namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_copyFromArray {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hkMultipleVertexBuffer {
public:
    struct VertexBufferInfo {
        hkRefPtr<hkReferencedObject> m_vertexBuffer;
        uint64_t m_lockedElements;
        uint8_t m_isLocked;
        VertexBufferInfo& operator=(const VertexBufferInfo& other);
    };
};

// src: PC_PDB_2019 0x141f61d90
template <>
hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>&
hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkMultipleVertexBuffer::VertexBufferInfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkMultipleVertexBuffer_VertexBufferInfo_copyFromArray

// @f4 0x141f61f40
namespace ns_hkArray_expandOne_hkMultipleVertexBuffer {
struct Entry
{
    uint16_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArray_expandOne_hkMultipleVertexBuffer(Array* array)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hkMultipleVertexBuffer

// @f4 0x141f61f90
namespace ns_hkArray_expandOne_hkMultipleVertexBuffer_2 {
class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

template <class Type>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

private:
    Type* m_pntr;
};

class hkMultipleVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkMeshVertexBuffer::LockedVertices* m_lockedVertices;
        hkBool m_isLocked;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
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
    Element& expandOne();
};

// src: PC_PDB_2019 0x141f61f90
template <>
hkMultipleVertexBuffer::VertexBufferInfo& hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkMultipleVertexBuffer::VertexBufferInfo));
    new (m_data + m_size) hkMultipleVertexBuffer::VertexBufferInfo;
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkMultipleVertexBuffer_2

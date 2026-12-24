// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141ac1c30
namespace ns_hkMemoryMeshBody_ctor_hkMemoryMeshBody {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    static void _reserveMore(hkMemoryAllocator&, void*, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class __declspec(novtable) hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    static void removeReferences(const hkReferencedObject* const*, int, int);
    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = other.m_ptr;
    }
    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    __forceinline int indexOf(const T& value, int startIndex = 0, int endIndex = -1) const
    {
        if (endIndex < 0) endIndex = m_size;
        for (int index = startIndex; index < endIndex; ++index)
            if (m_data[index] == value) return index;
        return -1;
    }
    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline void pushBack(const T& value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        this->m_data[this->m_size++] = value;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    __forceinline void* fastBlockAlloc(int size)
    {
        char* memory = static_cast<char*>(m_cur);
        char* next = memory + size;
        if (size <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return memory;
        }
        return allocateFromNewSlab(size);
    }
    __forceinline void fastBlockFree(void* memory, int size)
    {
        int alignedSize = (size + 15) & ~15;
        if (size <= m_slabSize && static_cast<char*>(memory) + alignedSize == m_cur && m_firstNonLifoEnd != memory)
            m_cur = memory;
        else
            slowBlockFree(memory, alignedSize);
    }
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
protected:
    void* allocateFromNewSlab(int);
    void slowBlockFree(void*, int);
public:
    class Implementation;
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr& operator=(const char*);
    ~hkStringPtr();
};


template<class T> __forceinline void hkDeallocateStack(T* memory, int count)
{
    int bytes = (count * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
    stack.fastBlockFree(memory, bytes);
}

template<class T> class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        if (capacity != 0)
        {
            hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
            this->m_data = static_cast<T*>(stack.fastBlockAlloc(
                (capacity * static_cast<int>(sizeof(T)) + 127) & ~127));
        }
        else
            this->m_data = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hkLocalArray<void*>) == 32, "local array size");

template<class T, class Storage> class hkEnum
{
public:
    Storage m_storage;
};
class hkVector4f
{
public:
    __m128 m_quad;
    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {}
    __forceinline void operator=(const hkVector4f& other) { m_quad = other.m_quad; }
};
class hkMatrix4f
{
public:
    hkVector4f m_col0, m_col1, m_col2, m_col3;
};
class hkMeshBoneIndexMapping;
struct hkIndexedTransformSetCinfo
{
    const hkMatrix4f* m_inverseMatrices;
    const hkMatrix4f* m_matrices;
    const short* m_matricesOrder;
    const hkStringPtr* m_matricesNames;
    int m_numMatrices;
    hkBool m_allTransformsAreAffine;
    const hkMeshBoneIndexMapping* m_indexMappings;
    int m_numIndexMappings;
};
class hkIndexedTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<short> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    hkBool m_allMatricesAreAffine;
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo&);
    virtual ~hkIndexedTransformSet();
    static __forceinline void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
static_assert(sizeof(hkIndexedTransformSet) == 104, "transform set size");
class __declspec(novtable) hkMeshBody : public hkReferencedObject
{
public:
    virtual ~hkMeshBody();
};
class hkMeshSystem : public hkReferencedObject {};
class __declspec(novtable) hkMeshVertexBuffer : public hkReferencedObject
{
public:
    virtual hkMeshVertexBuffer* clone() = 0;
};
class hkMeshMaterial;
struct hkMeshSection
{
    enum PrimitiveType { PRIMITIVE_TYPE_UNKNOWN };
    enum MeshSectionIndexType { INDEX_TYPE_NONE };
    hkEnum<PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, unsigned char> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};
static_assert(sizeof(hkMeshSection) == 64, "section size");
class __declspec(novtable) hkMeshShape : public hkReferencedObject
{
public:
    enum AccessFlags { ACCESS_INDICES = 1, ACCESS_VERTEX_BUFFER = 2 };
    virtual int getNumSections() const = 0;
    virtual void lockSection(int, unsigned char, hkMeshSection&) const = 0;
    virtual void unlockSection(const hkMeshSection&) const = 0;
};
struct hkVertexFormat
{
    enum ComponentType { TYPE_NONE };
    enum ComponentUsage { USAGE_NONE };
    struct Element
    {
        hkEnum<ComponentType, unsigned char> m_dataType;
        unsigned char m_numValues;
        hkEnum<ComponentUsage, unsigned char> m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
        unsigned char m_pad[3];
    };
    Element m_elements[32];
    int m_numElements;
    hkVertexFormat();
};
static_assert(sizeof(hkVertexFormat) == 260, "vertex format size");
class hkMemoryMeshBody : public hkMeshBody
{
public:
    hkMatrix4f m_transform;
    hkRefPtr<hkIndexedTransformSet> m_transformSet;
    hkRefPtr<const hkMeshShape> m_shape;
    hkArray<hkMeshVertexBuffer*> m_vertexBuffers;
    hkStringPtr m_name;
    hkMemoryMeshBody(hkMeshSystem* meshSystem, const hkMeshShape* shape,
        const hkMatrix4f& transform, hkIndexedTransformSetCinfo* transformSet);
    virtual ~hkMemoryMeshBody();
};
static_assert(sizeof(hkMemoryMeshBody) == 128, "mesh body size");

// src: PC_PDB_2019 0x141ac1c30
hkMemoryMeshBody::hkMemoryMeshBody(hkMeshSystem* meshSystem, const hkMeshShape* shape,
    const hkMatrix4f& transform, hkIndexedTransformSetCinfo* transformSet)
{
    m_name = "";
    if (transformSet)
    {
        m_transformSet = new hkIndexedTransformSet(*transformSet);
        m_transformSet->removeReference();
    }
    if (shape)
    {
        const int numSections = shape->getNumSections();
        hkLocalArray<hkMeshVertexBuffer*> buffers(numSections);
        hkLocalArray<hkMeshVertexBuffer*> uniqueBuffers(numSections);
        hkLocalArray<hkMeshVertexBuffer*> dynamicBuffers(numSections);
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshSection section;
            shape->lockSection(index, hkMeshShape::ACCESS_VERTEX_BUFFER, section);
            section.m_vertexBuffer->addReference();
            buffers.pushBack(section.m_vertexBuffer);
            shape->unlockSection(section);
        }
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshVertexBuffer* buffer = buffers[index];
            if (uniqueBuffers.indexOf(buffer) < 0)
                uniqueBuffers.pushBack(buffer);
        }
        const int numUniqueBuffers = uniqueBuffers.getSize();
        dynamicBuffers.setSize(numUniqueBuffers);
        hkVertexFormat dstFormat;
        for (int index = 0; index < numUniqueBuffers; ++index)
            dynamicBuffers[index] = uniqueBuffers[index]->clone();
        m_vertexBuffers.setSize(numSections);
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshVertexBuffer* buffer = dynamicBuffers[uniqueBuffers.indexOf(buffers[index])];
            buffer->addReference();
            m_vertexBuffers[index] = buffer;
        }
        hkReferencedObject::removeReferences(reinterpret_cast<const hkReferencedObject* const*>(buffers.begin()), buffers.getSize(), sizeof(hkMeshVertexBuffer*));
        hkReferencedObject::removeReferences(reinterpret_cast<const hkReferencedObject* const*>(dynamicBuffers.begin()), dynamicBuffers.getSize(), sizeof(hkMeshVertexBuffer*));
    }
    m_transform = transform;
    m_shape = shape;
}
}   // namespace ns_hkMemoryMeshBody_ctor_hkMemoryMeshBody

// @f4 0x141ac2450
namespace ns_hkMemoryMeshBody_dtor {
// src: PC_PDB_2019 0x141ac2450

extern "C" void* hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkMeshShape : public hkReferencedObject {
public:
    int m_dummy;
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkMemoryMeshBody : public hkReferencedObject {
public:
    unsigned long long m_fields[8];
    hkRefPtr<hkMeshShape> m_shape;
    hkRefPtr<hkMeshShape> m_transformSet;
    hkArray<hkMeshShape*> m_materials;
    hkStringPtr m_name;

    virtual ~hkMemoryMeshBody();
};

hkMemoryMeshBody::~hkMemoryMeshBody() {
    for (int i = 0; i < m_materials.m_size; ++i) {
        m_materials.m_data[i]->removeReference();
    }
}
}   // namespace ns_hkMemoryMeshBody_dtor

// @f4 0x141ac25c0
namespace ns_hkMemoryMeshBody_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ac25c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkMeshBody
{
public:
    virtual ~hkMeshBody();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x10];
};

class hkMemoryMeshBody : public hkMeshBody
{
public:
    hkMemoryMeshBody(hkFinishLoadedObjectFlag);

    uint8_t m_transform[0x40];   // 10 hkMatrix4f
    uint8_t m_transformSet[0x8];   // 50 hkRefPtr<hkIndexedTransformSet>
    uint8_t m_shape[0x8];   // 58 hkRefPtr<hkMeshShape const >
    uint8_t m_vertexBuffers[0x10];   // 60 hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>
    hkStringPtr m_name;   // 70
};

hkMemoryMeshBody::hkMemoryMeshBody(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace ns_hkMemoryMeshBody_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ac2770
namespace ns_hkLocalArray_hkMeshVertexBuffer_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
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

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshVertexBuffer;

// src: PC_PDB_2019 0x141ac2770
template <>
hkLocalArray<hkMeshVertexBuffer*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkMeshVertexBuffer*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_ctor

// @f4 0x141ac28f0
namespace ns_hkLocalArray_hkMeshVertexBuffer_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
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

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshVertexBuffer;

// src: PC_PDB_2019 0x141ac28f0
template <>
hkLocalArray<hkMeshVertexBuffer*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_dtor

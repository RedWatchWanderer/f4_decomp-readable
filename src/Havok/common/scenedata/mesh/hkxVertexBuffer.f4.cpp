// Functions of Havok/common/scenedata/mesh/hkxVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab56f0
namespace ns_hkArrayUtil_construct_hkxVertexDescription_ElementDecl {
class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const char* value);

private:
    const char* m_stringAndFlag;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void construct(Type* elements, int count, hkTrait::TraitBool<0>);
};
extern const char string_2[];

template <class Enum, class Storage>
class hkEnum
{
public:
    hkEnum(Enum value) : m_storage(static_cast<Storage>(value)) {}

private:
    Storage m_storage;
};

class hkxVertexDescription
{
public:
    enum DataType { TYPE_NONE = 0 };
    enum DataUsage { USAGE_NONE = 0 };

    struct ElementDecl
    {
        ElementDecl() : m_byteOffset(0), m_type(TYPE_NONE), m_usage(USAGE_NONE),
                        m_byteStride(0), m_channelID(string_2) {}

        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        hkStringPtr m_channelID;
    };
};

// src: PC_PDB_2019 0x141ab56f0
template <>
void hkArrayUtil::construct<hkxVertexDescription::ElementDecl>(
    hkxVertexDescription::ElementDecl* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkxVertexDescription::ElementDecl;
}
}   // namespace ns_hkArrayUtil_construct_hkxVertexDescription_ElementDecl

// @f4 0x141ab5830
namespace ns_hkxVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// Describes the layout of the vertices in a vertex buffer.  src: PC_PDB_2019
class hkxVertexDescription {
public:
    hkxVertexDescription();
    ~hkxVertexDescription();

    char m_decls[16];
};

// A vertex buffer: the vertex data and the description of its layout.  src: PC_PDB_2019
class hkxVertexBuffer : public hkReferencedObject {
public:
    // The vertex data, one array per element type.
    class VertexData {
    public:
        VertexData();
        ~VertexData();

        char m_storage[0x68];
    };

    hkxVertexBuffer() {}

    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hkxVertexBuffer* object = static_cast<hkxVertexBuffer*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hkxVertexBuffer) : object->m_memSize);
    }

    VertexData m_data;
    hkxVertexDescription m_desc;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x141ab5830
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hkxVertexBuffer>(void*);
}   // namespace ns_hkxVertexBuffer_scalar_deleting_dtor

// @f4 0x141ab5910
namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141ab5910
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(const char* s);

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}

    STORAGE m_storage;
};

// The default channel name string (in the game's read-only data).
extern const char string_2[];

class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE = 0
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0
    };

    struct ElementDecl
    {
        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID(string_2)
        {
        }

        unsigned int               m_byteOffset;
        hkEnum<DataType, hkUint16>  m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        unsigned int               m_byteStride;
        unsigned char              m_numElements;
        hkStringPtr                m_channelID;
    };
};

template hkxVertexDescription::ElementDecl& hkArrayBase<hkxVertexDescription::ElementDecl>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_expandOne

// @f4 0x141ab5a00
namespace ns_hkArray_expandOne_hkxVertexBuffer {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(const char* s);

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}

    STORAGE m_storage;
};

// The default channel name string (in the game's read-only data).
extern const char string_2[];

class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE = 0
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0
    };

    struct ElementDecl
    {
        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID(string_2)
        {
        }

        unsigned int               m_byteOffset;
        hkEnum<DataType, hkUint16>  m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        unsigned int               m_byteStride;
        unsigned char              m_numElements;
        hkStringPtr                m_channelID;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141ab5a00
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkxVertexDescription::ElementDecl& hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkxVertexBuffer

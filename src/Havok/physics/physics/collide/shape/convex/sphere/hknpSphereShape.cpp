// Functions of Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141578260
namespace ns_hknpSphereShape_createSphereShape {
class hkRefCountedProperties;

// src: reasoned names for the size and byte offset of the inline vertices
struct SphereVertexArray
{
    hkUint16 m_size;
    hkUint16 m_offset;

    hkVector4f* begin()
    {
        return reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(this) + m_offset);
    }
};

// src: PC_PDB_2019 0x141578260 and the base shape layout
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
protected:
    enum
    {
        CONVEX_DISPATCH = 1,
        SPHERE_FLAGS = 0x111
    };

    hknpShape(float radius)
    {
        m_convexRadius = radius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = CONVEX_DISPATCH;
        m_userData = 0;
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x141578260 and the relative vertex array layout
class hknpConvexShape : public hknpShape
{
protected:
    hknpConvexShape(float radius, hkUint16 vertexOffset, hkUint16 numVertices)
        : hknpShape(radius)
    {
        m_vertices.m_offset = vertexOffset;
        m_vertices.m_size = numVertices;
    }

    __declspec(align(16)) SphereVertexArray m_vertices;
};

// src: PC_PDB_2019 0x141578260
class hknpSphereShape : public hknpConvexShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius);

private:
    enum
    {
        NUM_VERTICES = 4,
        VERTEX_OFFSET = 16
    };

    hknpSphereShape(const hkVector4f& center, float radius)
        : hknpConvexShape(radius, VERTEX_OFFSET, NUM_VERTICES)
    {
        m_flags = SPHERE_FLAGS;
        hkVector4f* vertices = m_vertices.begin();
        vertices[0] = center;
        vertices[1] = center;
        vertices[2] = center;
        vertices[3] = center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }
};

// src: PC_PDB_2019 0x141578260
hknpSphereShape* hknpSphereShape::createSphereShape(const hkVector4f& center, float radius)
{
    const int allocationSize = sizeof(hknpSphereShape) + NUM_VERTICES * sizeof(hkVector4f);
    void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(allocationSize);
    hknpSphereShape* shape = new (storage) hknpSphereShape(center, radius);
    shape->setMemorySizeAndFlags(allocationSize);
    return shape;
}
}   // namespace ns_hknpSphereShape_createSphereShape

// @f4 0x141578360
namespace ns_hknpSphereShape_ctor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkFinishLoadedObjectFlag
{
public:
    int32_t unknown000;
};

class hknpConvexShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag);
    virtual void unknown000();
};

class hknpSphereShape : public hknpConvexShape
{
public:
    uint8_t unknown008[0x8];
    uint16_t unknown010;

    hknpSphereShape(hkFinishLoadedObjectFlag flag)
        : hknpConvexShape(flag)
    {
        if (flag.unknown000 != 0)
        {
            unknown010 |= 0x111;
        }
    }
};

hknpSphereShape hknpSphereShape_ctor(hkFinishLoadedObjectFlag flag)
{
    return hknpSphereShape(flag);
}
}   // namespace ns_hknpSphereShape_ctor

// @f4 0x1415783a0
namespace ns_hknpSphereShape_calcMinAngleBetweenFaces {
float hknpSphereShape_calcMinAngleBetweenFaces()
{
    return 3.1415927f;
}
}   // namespace ns_hknpSphereShape_calcMinAngleBetweenFaces

// @f4 0x1415783b0
namespace ns_hknpSphereShape_buildMassProperties {
struct Object {
    uint8_t unk00[0x14];
    float unk14;
    uint8_t unk18[0x18];
    uint16_t unk30;
    uint16_t unk32;
};

void hknpShapeUtil_buildSphereMassProperties(void* output, void* arg, void* end, float value, void* extra);
void hknpShape_buildMassProperties(Object* self, void* arg, void* extra);

void hknpSphereShape_buildMassProperties(Object* self, void* arg, void* extra)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x30;
    uint16_t offset = *reinterpret_cast<uint16_t*>(base + 2);
    int result;
    hknpShapeUtil_buildSphereMassProperties(&result, arg, base + offset, self->unk14, extra);
    if (result == 1)
        hknpShape_buildMassProperties(self, arg, extra);
}
}   // namespace ns_hknpSphereShape_buildMassProperties

// @f4 0x141578640
namespace ns_hkArrayBase_hkVector4f_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141578640
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkVector4f_reserve

// @f4 0x141578690
namespace ns_hknpConvexShape_allocateConvexShape {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct AllocatorObject
{
    virtual void unknown000();
    virtual void* unknown008(int size);
};

struct ThreadLocal
{
    uint8_t unknown000[0x58];
    AllocatorObject* allocator;
};

void* hknpConvexShape_allocateConvexShape(int numVertices, int sizeOfBaseClass, int& shapeSizeOut)
{
    int vertexPart = ((numVertices >> 2) * 64 + 15) & ~15;
    int basePart = ((sizeOfBaseClass + 15) & ~15) + 15;
    shapeSizeOut = (vertexPart + basePart) & ~15;

    ThreadLocal* local = (ThreadLocal*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = shapeSizeOut;
    return local->allocator->unknown008(size);
}
}   // namespace ns_hknpConvexShape_allocateConvexShape

// @f4 0x141578730
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_reserve {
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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Grows the capacity to at least n (doubling when that is larger). (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkResult _reserve2(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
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
    // src: PC_PDB_2019 0x141578730
    hkResult reserve(int n)
    {
        return this->_reserve2(Allocator::get(this), n);
    }
};

template hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserve(int n);
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_reserve

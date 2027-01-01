// Functions of Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141578260  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.cpp:33
namespace ns_hknpSphereShape_createSphereShape {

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

// @f4 0x141578360  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.cpp:24
namespace ns_hknpSphereShape_ctor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkFinishLoadedObjectFlag
{
public:
    int32_t m_finishing;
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
    uint16_t m_flags_m_storage;

    hknpSphereShape(hkFinishLoadedObjectFlag flag)
        : hknpConvexShape(flag)
    {
        if (flag.m_finishing != 0)
        {
            m_flags_m_storage |= 0x111;
        }
    }
};

hknpSphereShape hknpSphereShape_ctor(hkFinishLoadedObjectFlag flag)
{
    return hknpSphereShape(flag);
}
}   // namespace ns_hknpSphereShape_ctor

// @f4 0x1415783a0  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.cpp:43
float hknpSphereShape_calcMinAngleBetweenFaces()
{
    return 3.1415927f;
}

// @f4 0x1415783b0  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.cpp:48
namespace ns_hknpSphereShape_buildMassProperties {
struct hknpSphereShape {
    uint8_t unk00[0x14];
    float m_convexRadius;
    uint8_t unk18[0x18];
    uint16_t m_vertices_m_size;
    uint16_t m_vertices_m_offset;
};

void hknpShapeUtil_buildSphereMassProperties(void* output, void* arg, void* end, float value, void* extra);
void hknpShape_buildMassProperties(hknpSphereShape* self, void* arg, void* extra);

void hknpSphereShape_buildMassProperties(hknpSphereShape* self, void* massConfig, void* massPropertiesOut)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x30;
    uint16_t offset = *reinterpret_cast<uint16_t*>(base + 2);
    int result;
    hknpShapeUtil_buildSphereMassProperties(&result, massConfig, base + offset, self->m_convexRadius, massPropertiesOut);
    if (result == 1)
        hknpShape_buildMassProperties(self, massConfig, massPropertiesOut);
}
}   // namespace ns_hknpSphereShape_buildMassProperties

// @f4 0x141578640  Havok/common/base/container/array/hkarray.inl:76
template hkResult hkArrayBase<hkVector4f>::_reserve(hkMemoryAllocator&, int);

// @f4 0x141578690  Havok/physics/physics/collide/shape/convex/hknpConvexShape.inl:26
namespace ns_hknpConvexShape_allocateConvexShape {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void* blockAlloc(int size);
};

struct ThreadLocal
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

void* hknpConvexShape_allocateConvexShape(int numVertices, int sizeOfBaseClass, int& shapeSizeOut)
{
    int vertexPart = ((numVertices >> 2) * 64 + 15) & ~15;
    int basePart = ((sizeOfBaseClass + 15) & ~15) + 15;
    shapeSizeOut = (vertexPart + basePart) & ~15;

    ThreadLocal* local = (ThreadLocal*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = shapeSizeOut;
    return local->allocator->blockAlloc(size);
}
}   // namespace ns_hknpConvexShape_allocateConvexShape

// @f4 0x141578730  Havok/common/base/container/array/hkarray.h:346
template hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserve(int);

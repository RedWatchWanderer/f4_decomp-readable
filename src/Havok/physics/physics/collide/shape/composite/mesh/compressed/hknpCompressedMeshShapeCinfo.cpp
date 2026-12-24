// Functions of Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeCinfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141e13ba0
namespace ns_hknpCompressedMeshShapeCinfo_ctor {
// src: PC_PDB_2019 0x141e13ba0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_14
{
    hkBool_14() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_20
{
    hkBool_20() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_21
{
    hkBool_21() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

class hknpCompressedMeshShapeCinfo
{
public:
    hknpCompressedMeshShapeCinfo();
    virtual ~hknpCompressedMeshShapeCinfo();

    float m_convexRadius;   // 08
    hkBool m_mergeCoplanarTriangles;   // 0C hkBool
    float m_mergeCoplanarTrianglesTolerance;   // 10
    hkBool_14 m_flagInteriorTriangles;   // 14 hkBool
    float m_triangleDegeneracyTolerance;   // 18
    float m_maxConvexShapeError;   // 1C
    hkBool_20 m_preserveVertexOrder;   // 20 hkBool
    hkBool_21 m_optimizeForSpeed;   // 21 hkBool
    void* m_triangleIndexToShapeKeyMap;   // 28 hkArray<unsigned int,hkContainerHeapAllocator>*
    void* m_triangleIndexToVertexOrderMap;   // 30 hkArray<unsigned char,hkContainerHeapAllocator>*
};

hknpCompressedMeshShapeCinfo::hknpCompressedMeshShapeCinfo()
    : m_convexRadius(0.0f), m_mergeCoplanarTriangles(), m_mergeCoplanarTrianglesTolerance(0.00999999978f), m_flagInteriorTriangles(), m_triangleDegeneracyTolerance(1.00000001e-07f), m_maxConvexShapeError(340282001837565597733306976381245063168.0f), m_preserveVertexOrder(), m_optimizeForSpeed(), m_triangleIndexToShapeKeyMap(0), m_triangleIndexToVertexOrderMap(0)
{
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_ctor

// @f4 0x141e13bf0
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getNumVertices {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkGeometry
{
    uint8_t unknown000[0x18];
    int numVertices;
};

struct Base
{
    uint8_t unknown000[0x38];
};

class hknpDefaultCompressedMeshShapeCinfo : public Base
{
public:
    hkGeometry* geometry;
    uint8_t unknown040[0x10];

    int getNumVertices() const
    {
        if (geometry != nullptr)
        {
            return geometry->numVertices;
        }
        return 0;
    }
};

int hknpDefaultCompressedMeshShapeCinfo_getNumVertices(const hknpDefaultCompressedMeshShapeCinfo* object)
{
    return object->getNumVertices();
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getNumVertices

// @f4 0x141e13c10
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getNumTriangles {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkGeometry
{
    uint8_t unknown000[0x28];
    int unknown028;
};

struct hknpDefaultCompressedMeshShapeCinfo
{
    uint8_t unknown000[0x38];
    hkGeometry* geometry;
    uint8_t unknown040[0x10];
};

int hknpDefaultCompressedMeshShapeCinfo_getNumTriangles(const hknpDefaultCompressedMeshShapeCinfo* object)
{
    if (object->geometry != nullptr)
    {
        return object->geometry->unknown028;
    }
    return 0;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getNumTriangles

// @f4 0x141e13c30
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getVertex {
// Havok geometry and shape-cinfo types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141e13c30

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

template <typename T>
class hkArray
{
public:
    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c

    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hkGeometry : public hkReferencedObject
{
public:
    hkArray<hkVector4f> m_vertices; // 0x10
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();

private:
    unsigned long long m_reserved[6]; // 0x08
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    virtual void getVertex(int vi, hkVector4f& vertexOut) const;

private:
    const hkGeometry* m_geometry; // 0x38
};

void hknpDefaultCompressedMeshShapeCinfo::getVertex(int vi, hkVector4f& vertexOut) const
{
    vertexOut.m_quad = m_geometry->m_vertices[vi].m_quad;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getVertex

// @f4 0x141e13c50
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getIndices {
void hknpDefaultCompressedMeshShapeCinfo_getIndices(int64_t argument1,int argument2,uint32_t *argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)
           ((int64_t)argument2 * 0x10 + *(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x20));
  *argument3 = *value1;
  argument3[1] = value1[1];
  argument3[2] = value1[2];
  return;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getIndices

// @f4 0x141e13c80
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getTriangleShapeTag {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TriangleShapeTagEntry
{
    uint8_t unknown000[0xc];
    uint16_t triangleShapeTag;
    uint8_t unknown00e[2];
};

struct hknpDefaultCompressedMeshShapeCinfo_Data
{
    uint8_t unknown000[0x20];
    TriangleShapeTagEntry* triangleShapeTags;
};

struct hknpDefaultCompressedMeshShapeCinfo
{
    uint8_t unknown000[0x38];
    hknpDefaultCompressedMeshShapeCinfo_Data* data;
};

unsigned short hknpDefaultCompressedMeshShapeCinfo_getTriangleShapeTag(const hknpDefaultCompressedMeshShapeCinfo* object, int index)
{
    return object->data->triangleShapeTags[index].triangleShapeTag;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getTriangleShapeTag

// @f4 0x141e13ca0
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getNumConvexShapes {
// src: PC_PDB_2019 0x141e13ca0
class hknpDefaultCompressedMeshShapeCinfo {
public:
    virtual int getNumConvexShapes() const;
};

int hknpDefaultCompressedMeshShapeCinfo::getNumConvexShapes() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getNumConvexShapes

// @f4 0x141e13cb0
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getConvexShape {
struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* entries;
};

void* hknpDefaultCompressedMeshShapeCinfo_getConvexShape(const Table* table, int index)
{
    return (uint8_t*)table->entries + (int64_t)index * 128;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getConvexShape

// @f4 0x141e13cd0
namespace ns_hknpDefaultCompressedMeshShapeCinfo_getConvexShapeTag {
// Havok physics shape-cinfo types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141e13cd0

class hknpShapeInstance
{
public:
    unsigned long long m_reserved[11]; // 0x00
    unsigned short m_tag;              // 0x58
    unsigned long long m_rest[4];      // 0x60
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();

private:
    unsigned long long m_reserved[6]; // 0x08
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    virtual unsigned short getConvexShapeTag(int convexIndex) const;

private:
    const void* m_geometry;                  // 0x38
    const hknpShapeInstance* m_convexShapes; // 0x40
    int m_numConvexShapes;                   // 0x48
};

unsigned short hknpDefaultCompressedMeshShapeCinfo::getConvexShapeTag(int convexIndex) const
{
    return m_convexShapes[convexIndex].m_tag;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_getConvexShapeTag

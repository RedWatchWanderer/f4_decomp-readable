// Functions of Havok/common/visualize/serialize/hkDisplaySerializeIStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141a94e40
namespace ns_hkDisplaySerializeIStream_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkDisplaySerializeIStream_vftable[];
void hkIArchive_ctor_hkStreamReader_hkBool(void*, void*, int);

void* hkDisplaySerializeIStream_ctor(Object* apArg1, void* apArg2)
{
    hkIArchive_ctor_hkStreamReader_hkBool(apArg1, apArg2, 0);
    apArg1->m0 = hkDisplaySerializeIStream_vftable;
    return apArg1;
}
}   // namespace ns_hkDisplaySerializeIStream_ctor

// @f4 0x141a94e70
namespace ns_hkDisplaySerializeIStream_readQuadVector4 {
// hkDisplaySerializeIStream::readQuadVector4: reads x, y, z of a vector and clears w.
// src: symbol map (?readQuadVector4@hkDisplaySerializeIStream@@QEAAXAEAVhkVector4f@@@Z)

class hkVector4f
{
public:
    float m_quad[4];
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
};

void hkDisplaySerializeIStream::readQuadVector4(hkVector4f& v)
{
    readArrayGeneric(&v, 4, 3);
    v.m_quad[3] = 0.0f;
}
}   // namespace ns_hkDisplaySerializeIStream_readQuadVector4

// @f4 0x141a94ea0
namespace ns_hkDisplaySerializeIStream_readTransform {
// src: PC_PDB_2019 0x141a94ea0
extern const float real_3f800000;
class hkVector4f { public: __m128 q; };
class hkQuaternionf { public: __declspec(align(16)) float v[4]; };
class hkRotationf {
public:
  __declspec(align(16)) float m[12];
  void set(const hkQuaternionf& q);
};
class hkTransformf {
public:
  hkRotationf m_rotation;
  hkVector4f m_translation;
};
class hkIArchive {
public:
  void readArrayGeneric(void* p, int size, int count);
};
class hkDisplaySerializeIStream : public hkIArchive {
public:
  void readTransform(hkTransformf& t);
};
void hkDisplaySerializeIStream::readTransform(hkTransformf& t)
{
  hkVector4f trans;
  readArrayGeneric(&trans, 4, 3);
  ((float*)&trans)[3] = real_3f800000;
  hkQuaternionf q;
  readArrayGeneric(&q, 4, 4);
  _mm_store_ps((float*)&t.m_translation, _mm_load_ps((float*)&trans));
  t.m_rotation.set(q);
}
}   // namespace ns_hkDisplaySerializeIStream_readTransform

// @f4 0x141a94f10
namespace ns_hkDisplaySerializeIStream_readTriangle {
struct IntTriple
{
    int x;
    int y;
    int z;
};
void hkIArchive_readArrayGeneric(void*,void**,int,int);

void hkDisplaySerializeIStream_readTriangle(void* stream, IntTriple* out)
{
    int value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->x = value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->y = value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->z = value;
}
}   // namespace ns_hkDisplaySerializeIStream_readTriangle

// @f4 0x141a94f90
namespace ns_hkDisplaySerializeIStream_readGeometry {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;  // 10
    hkArray<Triangle> m_triangles;   // 20
};

class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);

    hkInt32 read32()
    {
        hkInt32 i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }

    char pad00[0x20];
};

class hkDisplaySerializeIStream : public hkIArchive {
public:
    void readGeometry(hkGeometry& g);
    void readTriangle(hkGeometry::Triangle& t);
    void readVectorArray(hkArray<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a94f90
void hkDisplaySerializeIStream::readGeometry(hkGeometry& g)
{
    readVectorArray(g.m_vertices);
    int numTriangles = read32();
    for (int i = 0; i < numTriangles; i++) {
        readTriangle(*g.m_triangles.expandBy(1));
    }
}
}   // namespace ns_hkDisplaySerializeIStream_readGeometry

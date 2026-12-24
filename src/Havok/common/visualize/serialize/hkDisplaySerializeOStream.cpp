// Functions of Havok/common/visualize/serialize/hkDisplaySerializeOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a91020
namespace ns_hkDisplaySerializeOStream_writeDisplayGeometry {
class hkOArchive {
public:
    hkUint8 m_pad[0x20];
    void write8u(hkUint8 u);
    int writeRaw(const void* buf, int nbytes);
};

extern "C" void hkOArchive_writeFloat32(hkOArchive* ar, float f);
extern "C" void hkOArchive_write32(hkOArchive* ar, int v);

struct hkGeometry {};

class hkDisplayGeometry : public hkReferencedObject {
public:
    hkGeometry* m_geometry;   // +0x10
    hkUint8 m_pad0[8];
    hkTransformf m_transform; // +0x20
    int m_type;               // +0x60
    hkUint8 m_pad1[0x0c];
};

class hkDisplaySphere : public hkDisplayGeometry {
public:
    hkVector4f m_sphere;      // +0x70
    int m_xRes;               // +0x80
};

class hkDisplayCapsule : public hkDisplayGeometry {
public:
    hkVector4f m_top;         // +0x70
    hkVector4f m_bottom;      // +0x80
    float m_radius;           // +0x90
    int m_numSides;           // +0x94
    int m_numHeightSegments;  // +0x98
};

class hkDisplayTaperedCapsule : public hkDisplayGeometry {
public:
    hkVector4f m_top;         // +0x70
    hkVector4f m_bottom;      // +0x80
    float m_bottomRadius;     // +0x90
    float m_topRadius;        // +0x94
    int m_numSides;           // +0x98
    int m_numHeightSegments;  // +0x9c
};

class hkDisplayBox : public hkDisplayGeometry {
public:
    hkVector4f m_halfExtents; // +0x70
};

class hkDisplayAABB : public hkDisplayGeometry {
public:
    const hkVector4f& getMinExtent();
    const hkVector4f& getMaxExtent();
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f getPosition();
    hkVector4f getAxis();
    int getNumSegments();
};

extern "C" float hkDisplayCone_getAngle(hkDisplayCone* c);
extern "C" float hkDisplayCone_getHeight(hkDisplayCone* c);

class hkDisplaySemiCircle : public hkDisplayGeometry {
public:
    hkVector4f getNormal();
    float getThetaMax();
    int getNumSegments();
};

extern "C" hkVector4f* hkDisplaySemiCircle_getCenter(hkDisplaySemiCircle* sc, hkVector4f* out);
extern "C" hkVector4f* hkDisplaySemiCircle_getPerp(hkDisplaySemiCircle* sc, hkVector4f* out);
extern "C" float hkDisplaySemiCircle_getRadius(hkDisplaySemiCircle* sc);
extern "C" float hkDisplaySemiCircle_getThetaMin(hkDisplaySemiCircle* sc);

class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkVector4f& getCenter();
};

extern "C" const hkVector4f* hkDisplayPlane_getNormal(hkDisplayPlane* p);
extern "C" const hkVector4f* hkDisplayPlane_getPerpToNormal(hkDisplayPlane* p);
extern "C" const float* hkDisplayPlane_getExtents(hkDisplayPlane* p);

class hkDisplayMesh : public hkDisplayGeometry {
public:
    int getSeriaizedMeshDataSize() const;
    const char* getSeriaizedMeshData() const;
    void freeSerializedMeshData();
};

class hkDisplayWireframe : public hkDisplayGeometry {
public:
    hkArray<hkVector4f> m_lines; // +0x70
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeTransform(const hkTransformf& t);
    void writeGeometry(const hkGeometry& g);
    void writeQuadVector4(const hkVector4f& v);
    void writeVectorArray(const hkArrayBase<hkVector4f>& a);

    void writeDisplayGeometry(hkDisplayGeometry* dg);
};

void hkDisplaySerializeOStream::writeDisplayGeometry(hkDisplayGeometry* dg) {
    int type = dg->m_type;
    write8u((hkUint8)type);
    hkVector4f tmp1, tmp3;
    switch (type) {
    case 6:
        writeTransform(dg->m_transform);
        writeGeometry(*dg->m_geometry);
        break;
    case 1: {
        hkDisplaySphere* s = (hkDisplaySphere*)dg;
        writeTransform(s->m_transform);
        hkVector4f pos = s->m_sphere;
        hkOArchive_writeFloat32(this, s->m_sphere.getComponent<3>().getReal());
        writeQuadVector4(pos);
        hkOArchive_write32(this, s->m_xRes);
        hkOArchive_write32(this, 0);
        break;
    }
    case 8:
    case 9: {
        hkDisplayCapsule* c = (hkDisplayCapsule*)dg;
        writeTransform(c->m_transform);
        hkOArchive_writeFloat32(this, c->m_radius);
        writeQuadVector4(c->m_top);
        writeQuadVector4(c->m_bottom);
        hkOArchive_write32(this, c->m_numSides);
        hkOArchive_write32(this, c->m_numHeightSegments);
        break;
    }
    case 10: {
        hkDisplayTaperedCapsule* tc = (hkDisplayTaperedCapsule*)dg;
        writeTransform(tc->m_transform);
        hkOArchive_writeFloat32(this, tc->m_topRadius);
        hkOArchive_writeFloat32(this, tc->m_bottomRadius);
        writeQuadVector4(tc->m_top);
        writeQuadVector4(tc->m_bottom);
        hkOArchive_write32(this, tc->m_numSides);
        hkOArchive_write32(this, tc->m_numHeightSegments);
        break;
    }
    case 2: {
        hkDisplayBox* b = (hkDisplayBox*)dg;
        writeTransform(b->m_transform);
        writeQuadVector4(b->m_halfExtents);
        break;
    }
    case 3: {
        hkDisplayAABB* a = (hkDisplayAABB*)dg;
        writeQuadVector4(a->getMinExtent());
        writeQuadVector4(a->getMaxExtent());
        break;
    }
    case 4: {
        hkDisplayCone* cone = (hkDisplayCone*)dg;
        writeQuadVector4(cone->getPosition());
        writeQuadVector4(cone->getAxis());
        hkOArchive_writeFloat32(this, hkDisplayCone_getAngle(cone));
        hkOArchive_writeFloat32(this, hkDisplayCone_getHeight(cone));
        hkOArchive_write32(this, cone->getNumSegments());
        break;
    }
    case 5: {
        hkDisplaySemiCircle* sc = (hkDisplaySemiCircle*)dg;
        writeQuadVector4(*hkDisplaySemiCircle_getCenter(sc, &tmp1));
        writeQuadVector4(sc->getNormal());
        writeQuadVector4(*hkDisplaySemiCircle_getPerp(sc, &tmp3));
        hkOArchive_writeFloat32(this, hkDisplaySemiCircle_getRadius(sc));
        hkOArchive_writeFloat32(this, hkDisplaySemiCircle_getThetaMin(sc));
        hkOArchive_writeFloat32(this, sc->getThetaMax());
        hkOArchive_write32(this, sc->getNumSegments());
        break;
    }
    case 7: {
        hkDisplayPlane* p = (hkDisplayPlane*)dg;
        writeQuadVector4(p->getCenter());
        writeQuadVector4(*hkDisplayPlane_getNormal(p));
        writeQuadVector4(*hkDisplayPlane_getPerpToNormal(p));
        hkOArchive_writeFloat32(this, *hkDisplayPlane_getExtents(p));
        break;
    }
    case 11: {
        hkDisplayMesh* m = (hkDisplayMesh*)dg;
        hkOArchive_write32(this, m->getSeriaizedMeshDataSize());
        int sz = m->getSeriaizedMeshDataSize();
        writeRaw(m->getSeriaizedMeshData(), sz);
        m->freeSerializedMeshData();
        break;
    }
    case 12: {
        hkDisplayWireframe* wf = (hkDisplayWireframe*)dg;
        writeTransform(wf->m_transform);
        writeVectorArray(wf->m_lines);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkDisplaySerializeOStream_writeDisplayGeometry

// @f4 0x141a913d0
namespace ns_hkDisplaySerializeOStream_writeHash {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkOArchive_write64u(void*, void*);

void hkDisplaySerializeOStream_writeHash(void* apArg1, Object* apArg2)
{
    hkOArchive_write64u(apArg1, apArg2->m0);
}
}   // namespace ns_hkDisplaySerializeOStream_writeHash

// @f4 0x141a913e0
namespace ns_hkDisplaySerializeOStream_writeAabb {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkDisplaySerializeOStream_writeQuadVector4(void*, void*);

void hkDisplaySerializeOStream_writeAabb(void* apArg1, Object* apArg2)
{
    hkDisplaySerializeOStream_writeQuadVector4(apArg1, apArg2);
    hkDisplaySerializeOStream_writeQuadVector4(apArg1, &apArg2->m10);
}
}   // namespace ns_hkDisplaySerializeOStream_writeAabb

// @f4 0x141a91420
namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkGeometry {
extern uint64_t hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f(uint64_t);

int hkDisplaySerializeOStream_computeBytesRequired_hkGeometry(int64_t argument1)
{
  int value1;

  value1 = (int)hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f((uint64_t)(argument1 + 0x10));
  return value1 + *(int *)(argument1 + 0x28) * 0xc + 4;
}
}   // namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkGeometry

// @f4 0x141a91450
namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f {
struct Container
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t count;
};

uint32_t hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f(const Container* container)
{
    return container->count * 12 + 4;
}
}   // namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f

// @f4 0x141a91470
namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry {
// src: PC_PDB_2019 0x141a91470

class hkGeometry;

class __declspec(align(16)) hkVector4f
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkArray : public hkArrayBase<T>
{
};

class hkReferencedObject
{
public:
    void* m_vtable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

enum hkDisplayGeometryType
{
    HK_DISPLAY_INVALID = 0,
    HK_DISPLAY_POINT = 1,
    HK_DISPLAY_LINE = 2,
    HK_DISPLAY_TRIANGLE = 3,
    HK_DISPLAY_BOX = 4,
    HK_DISPLAY_NODE = 5,
    HK_DISPLAY_GEOMETRY = 6,
    HK_DISPLAY_SPHERE = 7,
    HK_DISPLAY_CAPSULE = 8,
    HK_DISPLAY_PLANE = 9,
    HK_DISPLAY_CYLINDER = 10,
    HK_DISPLAY_MESH = 11,
    HK_DISPLAY_SPLINE = 12
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    hkDisplayGeometryType m_type;
};

class hkDisplayMesh : public hkDisplayGeometry
{
};

class hkDisplaySplineGeometry : public hkDisplayGeometry
{
public:
    hkArray<hkVector4f> m_points;
};

class hkDisplaySerializeOStream
{
public:
    static unsigned int computeBytesRequired(hkDisplayGeometry* dg);
};

unsigned int hkDisplaySerializeOStream_computeBytesRequired_hkGeometry(const hkGeometry& geometry);
unsigned int hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f(const hkArrayBase<hkVector4f>& array);
void hkDisplayMesh_serializeMeshData(hkDisplayGeometry* mesh);
int hkDisplayMesh_getSeriaizedMeshDataSize(const hkDisplayGeometry* mesh);

unsigned int hkDisplaySerializeOStream::computeBytesRequired(hkDisplayGeometry* dg)
{
    unsigned int bytesRequired = 1;
    switch (dg->m_type)
    {
    case HK_DISPLAY_GEOMETRY:
        bytesRequired = hkDisplaySerializeOStream_computeBytesRequired_hkGeometry(*dg->m_geometry) + 0x1d;
        break;
    case HK_DISPLAY_POINT:
        bytesRequired = 0x35;
        break;
    case HK_DISPLAY_CAPSULE:
    case HK_DISPLAY_PLANE:
        bytesRequired = 0x41;
        break;
    case HK_DISPLAY_CYLINDER:
        bytesRequired = 0x45;
        break;
    case HK_DISPLAY_LINE:
    case HK_DISPLAY_SPHERE:
        bytesRequired = 0x29;
        break;
    case HK_DISPLAY_TRIANGLE:
        bytesRequired = 0x19;
        break;
    case HK_DISPLAY_BOX:
        bytesRequired = 0x25;
        break;
    case HK_DISPLAY_NODE:
        bytesRequired = 0x35;
        break;
    case HK_DISPLAY_MESH:
        hkDisplayMesh_serializeMeshData(dg);
        bytesRequired = hkDisplayMesh_getSeriaizedMeshDataSize(dg) + 5;
        break;
    case HK_DISPLAY_SPLINE:
        bytesRequired = hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase_hkVector4f(((hkDisplaySplineGeometry*)dg)->m_points) + 0x1d;
        break;
    }
    return bytesRequired;
}
}   // namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry

// @f4 0x141a91580
namespace ns_hkDisplaySerializeOStream_operator_delete {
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

void hkDisplaySerializeOStream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplaySerializeOStream_operator_delete

// @f4 0x141a915d0
namespace ns_hkDisplaySerializeOStream_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkOArchive_dtor(hkReferencedObject* self);

void* hkDisplaySerializeOStream_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkOArchive_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkDisplaySerializeOStream_scalar_deleting_dtor

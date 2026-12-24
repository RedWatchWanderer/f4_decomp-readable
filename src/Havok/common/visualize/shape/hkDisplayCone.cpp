// Functions of Havok/common/visualize/shape/hkDisplayCone in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aa98c0
namespace ns_hkDisplayCone_ctor_void {
// src: PC_PDB_2019 0x141aa98c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char hkDisplayGeometry_vftable[];
extern char hkDisplayCone_vftable[];

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

class hkDisplayCone
{
public:
    hkDisplayCone();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_startPos;   // 70 hkVector4f
    struct { __m128 unk00; } m_coneAxis;   // 80 hkVector4f
    int m_numSegments;   // 90
    float m_coneAngle;   // 94
    float m_coneHeight;   // 98
};

hkDisplayCone::hkDisplayCone()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x4;
    unk10 = 0;
    ((void**)this)[0] = (void*)hkDisplayGeometry_vftable;
    unk20 = g_vectorfConstants_29_m128_f32_0;
    unk30 = g_vectorfConstants_30_m128_f32_0;
    unk40 = g_vectorfConstants_31_m128_f32_0;
    unk50 = _mm_setzero_ps();
    m_startPos.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)hkDisplayCone_vftable;
    m_numSegments = 0;
    m_coneAngle = 0.0f;
    m_coneHeight = 0.0f;
    m_coneAxis.unk00 = _mm_setzero_ps();
}
}   // namespace ns_hkDisplayCone_ctor_void

// @f4 0x141aa9940
namespace ns_hkDisplayCone_setParameters {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 components;
};

struct hkDisplayCone
{
    uint8_t unknown000[0x70];
    hkVector4f unknown070;
    hkVector4f unknown080;
    int32_t unknown090;
    float unknown094;
    float unknown098;
};

void hkDisplayCone_setParameters(hkDisplayCone* object, float first, float second, int value,
                   const hkVector4f& firstVector, const hkVector4f& secondVector)
{
    object->unknown094 = first;
    object->unknown070.components = secondVector.components;
    object->unknown080.components = firstVector.components;
    object->unknown098 = second;
    object->unknown090 = value;
}
}   // namespace ns_hkDisplayCone_setParameters

// @f4 0x141aa9980
namespace ns_hkDisplayCone_buildGeometry {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkGeometry() {}
    virtual ~hkGeometry() {}

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkDisplayGeometry : public hkReferencedObject {
    hkGeometry* m_geometry;
    char pad_18[0x58];
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f m_position;
    char pad_80[0x10];
    int m_numSegments;

protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator>& verts);

public:
    void buildGeometry();
};

void hkDisplayCone::buildGeometry() {
    m_geometry = new hkGeometry();
    generateConeVertices(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_position);
    m_geometry->m_triangles.setSize(m_numSegments);

    int i = 0;
    for (; i < m_numSegments - 1; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = m_numSegments;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }

    hkGeometry::Triangle& last = m_geometry->m_triangles[i];
    last.m_a = m_numSegments;
    last.m_b = 0;
    last.m_c = i;
    last.m_material = -1;
}
}   // namespace ns_hkDisplayCone_buildGeometry

// @f4 0x141aa9c80
namespace ns_hkDisplayCone_getPosition {
// src: PC_PDB_2019 0x141aa9c80
// hkDisplayCone::getPosition
// Returns the start position of the display cone as a four-float vector.

class hkVector4f
{
public:
    __m128 m_quad;   // 0x00
};

class hkDisplayCone
{
public:
    hkVector4f getPosition();

private:
    // The hkDisplayGeometry part of the object precedes the cone fields; this accessor
    // reads only the start position.
    unsigned char m_inheritedState[0x70];
    hkVector4f m_startPos;   // 0x70
};

hkVector4f hkDisplayCone::getPosition()
{
    return m_startPos;
}
}   // namespace ns_hkDisplayCone_getPosition

// @f4 0x141aa9ca0
namespace ns_hkDisplayCone_getAxis {
// src: PC_PDB_2019 0x141aa9ca0
//
// hkDisplayCone::getAxis: hands back the cone's axis vector. The display
// geometry the cone is built on is not modelled here, so the vector is read at
// the offset the layout gives it.

class hkVector4f
{
public:
	__m128 m_quad;   // +0
};

class hkDisplayCone
{
public:
	hkVector4f getAxis();
};

hkVector4f hkDisplayCone::getAxis()
{
	return *(const hkVector4f*)((char*)this + 0x80);
}
}   // namespace ns_hkDisplayCone_getAxis

// @f4 0x141aa9cc0
namespace ns_hkDisplayCone_getHeight {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    float m98; // +0x98
};


float hkDisplayCone_getHeight(Object* apArg1)
{
    return apArg1->m98;
}
}   // namespace ns_hkDisplayCone_getHeight

// @f4 0x141aa9cd0
namespace ns_hkDisplayCone_getAngle {
struct Object;

struct Object
{
    uint8_t pad0[0x94];
    float m94; // +0x94
};


float hkDisplayCone_getAngle(Object* apArg1)
{
    return apArg1->m94;
}
}   // namespace ns_hkDisplayCone_getAngle

// @f4 0x141aa9ce0
namespace ns_hkDisplayCone_getNumSegments {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    int value;
};
int hkDisplayCone_getNumSegments(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkDisplayCone_getNumSegments

// @f4 0x141aa9ef0
namespace ns_hkDisplayCone_operator_delete {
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

void hkDisplayCone_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplayCone_operator_delete

// @f4 0x141aa9f40
namespace ns_hkDisplayCone_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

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
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayCone_scalar_deleting_dtor

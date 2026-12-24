// Functions of Havok/common/visualize/shape/hkDisplaySemiCircle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141aaa050
namespace ns_hkDisplaySemiCircle_ctor_void {
// src: PC_PDB_2019 0x141aaa050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char hkDisplayGeometry_vftable[];
extern char hkDisplaySemiCircle_vftable[];

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

class hkDisplaySemiCircle
{
public:
    hkDisplaySemiCircle();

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
    struct { __m128 unk00; } m_normal;   // 70 hkVector4f
    struct { __m128 unk00; } m_perp;   // 80 hkVector4f
    struct { __m128 unk00; } m_center;   // 90 hkVector4f
    float m_thetaMin;   // A0
    float m_thetaMax;   // A4
    float m_radius;   // A8
    int m_numSegments;   // AC
};

hkDisplaySemiCircle::hkDisplaySemiCircle()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x5;
    unk10 = 0;
    ((void**)this)[0] = (void*)hkDisplayGeometry_vftable;
    unk20 = g_vectorfConstants_29_m128_f32_0;
    unk30 = g_vectorfConstants_30_m128_f32_0;
    unk40 = g_vectorfConstants_31_m128_f32_0;
    unk50 = _mm_setzero_ps();
    m_normal.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)hkDisplaySemiCircle_vftable;
    m_thetaMin = 0.0f;
    m_thetaMax = 0.0f;
    m_radius = 0.0f;
    m_numSegments = 0;
    m_center.unk00 = _mm_setzero_ps();
    m_perp.unk00 = _mm_setzero_ps();
}
}   // namespace ns_hkDisplaySemiCircle_ctor_void

// @f4 0x141aaa3b0
namespace ns_hkDisplaySemiCircle_getNormal {
// src: PC_PDB_2019 0x141aaa3b0
//
// Returns the semi-circle's normal vector.

class hkVector4f {
public:
    __m128 m_quad;   // +0x00
};

class hkDisplaySemiCircle {
public:
    unsigned char pad_0000[0x70];
    hkVector4f m_normal;   // +0x70

    hkVector4f getNormal() const;
};

hkVector4f hkDisplaySemiCircle::getNormal() const
{
    return m_normal;
}
}   // namespace ns_hkDisplaySemiCircle_getNormal

// @f4 0x141aaa3d0
namespace ns_hkDisplaySemiCircle_getCenter {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    __m128 values;
};

class hkDisplaySemiCircle
{
    uint8_t unknown000[0x70];
    uint8_t unknown070[0x20];
    hkVector4f center;
    uint8_t unknown0a0[0x10];
public:
    hkVector4f getCenter();
};

hkVector4f hkDisplaySemiCircle::getCenter()
{
    return center;
}
}   // namespace ns_hkDisplaySemiCircle_getCenter

// @f4 0x141aaa3f0
namespace ns_hkDisplaySemiCircle_getPerp {
// A 16-byte vector, 16-byte aligned like the engine's SSE values.
struct Vec16
{
    __m128 Value;
};

// An object that keeps a vector in its tail.
class VecHolder
{
public:
    Vec16* hkDisplaySemiCircle_getPerp(Vec16* out);

private:
    unsigned char Header[0x80];     // 0x00
    Vec16 Value;                    // 0x80
};

// src: PC_PDB_2019 0x141aaa3f0
Vec16* VecHolder::hkDisplaySemiCircle_getPerp(Vec16* out)
{
    *out = Value;
    return out;
}
}   // namespace ns_hkDisplaySemiCircle_getPerp

// @f4 0x141aaa410
namespace ns_hkDisplaySemiCircle_getThetaMin {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    float ma0; // +0xa0
};


float hkDisplaySemiCircle_getThetaMin(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace ns_hkDisplaySemiCircle_getThetaMin

// @f4 0x141aaa420
namespace ns_hkDisplaySemiCircle_getThetaMax {
struct Object;

struct Object
{
    uint8_t pad0[0xa4];
    float ma4; // +0xa4
};


float hkDisplaySemiCircle_getThetaMax(Object* apArg1)
{
    return apArg1->ma4;
}
}   // namespace ns_hkDisplaySemiCircle_getThetaMax

// @f4 0x141aaa430
namespace ns_hkDisplaySemiCircle_getRadius {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float hkDisplaySemiCircle_getRadius(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace ns_hkDisplaySemiCircle_getRadius

// @f4 0x141aaa440
namespace ns_hkDisplaySemiCircle_getNumSegments {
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
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned int unka8;
    int value;
};
int hkDisplaySemiCircle_getNumSegments(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkDisplaySemiCircle_getNumSegments

// @f4 0x141aaa450
namespace ns_hkDisplaySemiCircle_generatePoints {
// src: PC_PDB_2019 0x141aaa450

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkContainerHeapAllocator {};

class hkVector4f {
public:
    __m128 m_quad;
    void setRotatedDir(const class hkMatrix3f& r, const hkVector4f& v);
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

extern "C" void hkRotationf_setAxisAngle_hkVector4f_float(hkMatrix3f* mat, const hkVector4f& axis, float angle);

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDisplaySemiCircle {
protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut);

    unsigned char m_f00[0x70];
    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSteps;
};

void hkDisplaySemiCircle::generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut) {
    float step = (m_thetaMax - m_thetaMin) / (float)m_numSteps;
    hkMatrix3f mat;
    hkRotationf_setAxisAngle_hkVector4f_float(&mat, m_normal, m_thetaMin);

    hkVector4f cur;
    __m128 rad = _mm_set1_ps(m_radius);
    cur.m_quad = _mm_mul_ps(rad, m_perp.m_quad);
    cur.setRotatedDir(mat, cur);
    cur.m_quad = _mm_add_ps(cur.m_quad, m_center.m_quad);

    hkRotationf_setAxisAngle_hkVector4f_float(&mat, m_normal, step);

    int n = m_numSteps + 2;
    int cap = pointsOut.m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int newCap = n;
        if (n < cap * 2) {
            newCap = cap * 2;
        }
        hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, &pointsOut, newCap, 0x10);
    }
    pointsOut.m_size = n;
    pointsOut.m_data[0].m_quad = cur.m_quad;

    for (int i = 0; i <= m_numSteps; ++i) {
        hkVector4f tmp;
        tmp.m_quad = _mm_sub_ps(cur.m_quad, m_center.m_quad);
        tmp.setRotatedDir(mat, tmp);
        tmp.m_quad = _mm_add_ps(tmp.m_quad, m_center.m_quad);
        pointsOut.m_data[i + 1].m_quad = tmp.m_quad;
        cur.m_quad = tmp.m_quad;
    }
}
}   // namespace ns_hkDisplaySemiCircle_generatePoints

// @f4 0x141aaa5d0
namespace ns_hkDisplaySemiCircle_operator_delete {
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

void hkDisplaySemiCircle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplaySemiCircle_operator_delete

// @f4 0x141aaa620
namespace ns_hkDisplaySemiCircle_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplaySemiCircle_scalar_deleting_dtor

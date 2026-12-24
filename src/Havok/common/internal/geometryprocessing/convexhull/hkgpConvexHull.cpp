// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141819230
namespace ns_hkgpConvexHull_getOrientedBoundingBox {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getOrientedBoundingBox(void*);

void hkgpConvexHull_getOrientedBoundingBox(Object* apArg1)
{
    hkgpConvexHullImpl_getOrientedBoundingBox(apArg1->m10);
}
}   // namespace ns_hkgpConvexHull_getOrientedBoundingBox

// @f4 0x141819240
namespace ns_hkgpConvexHull_getOrientedRectangle {
struct hkVector4f {
  __m128 m_quad;
};

struct hkTransformf {
  hkVector4f m_rotation[3];
  hkVector4f m_translation;
};

struct hkgpConvexHullImpl;
void hkgpConvexHullImpl_getOrientedRectangle(hkgpConvexHullImpl* a_impl, hkVector4f* a_result, hkVector4f const* a_projection, hkVector4f* a_halfExtents, hkTransformf* a_transform);

// src: PC_PDB_2019 0x141819240
struct hkgpConvexHull {
  void* unk00;
  void* unk08;
  hkgpConvexHullImpl* m_data;  // 10

  void getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const;
};

void hkgpConvexHull::getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const
{
  hkVector4f result[1];
  hkgpConvexHullImpl_getOrientedRectangle(m_data, result, &projectionPlane, &halfExtents, &worldTransform);
}
}   // namespace ns_hkgpConvexHull_getOrientedRectangle

// @f4 0x141819290
namespace ns_hkgpConvexHull_getProjectionPlane {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};


void* hkgpConvexHull_getProjectionPlane(Object* apArg1)
{
    return &apArg1->m10->m100;
}
}   // namespace ns_hkgpConvexHull_getProjectionPlane

// @f4 0x1418192b0
namespace ns_hkgpConvexHull_getNumPlanes {
extern "C" {
    extern const char string_1507[];
    extern const char string_1508[];
}

struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x70];
    int m70;
    uint8_t pad74[0x174];
    int m1e8;
    uint8_t pad1ec[0x2];
    uint8_t m1ee;
};

class hkErrStream
{
public:
    virtual ~hkErrStream();
};

void hkErrStream_ctor(void* stream, void* buffer, int size);
int hkError_messageError(int id, void* buffer, const char* file, int line);
void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
void* hkOstream_operator_shl_u_int(void* stream, unsigned int value);
void hkErrStream_dtor(void* stream);

int hkgpConvexHull_getNumPlanes(Object* apArg1)
{
    uint8_t buffer[0x200];
    uint8_t streamStorage[0x20];

    if (apArg1->m10->m1ee == 0)
    {
        Object2* value = apArg1->m10;
        hkErrStream_ctor(streamStorage, buffer, 0x200);
        void* stream = hkOstream_operator_shl_hkOStream_2(streamStorage, "No index available (");
        stream = hkOstream_operator_shl_u_int(stream, value->m1e8);
        hkOstream_operator_shl_hkOStream_2(stream, string_1507);
        int result = hkError_messageError(0x79f9d886, buffer, string_1508, 0x166);
        if (result != 0)
            __debugbreak();
        hkErrStream_dtor(streamStorage);
    }

    return apArg1->m10->m70;
}
}   // namespace ns_hkgpConvexHull_getNumPlanes

// @f4 0x141819380
namespace ns_hkgpConvexHull_getPlane {
struct Element
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Inner
{
    uint8_t unk000[0x68];
    Element* data;
    uint8_t unk070[0x178];
    uint32_t indexValue;
    uint8_t unk1ec[2];
    uint8_t flag;
};

struct Outer
{
    uint8_t unk000[0x10];
    Inner* inner;
};

struct StringBuilder
{
    uint8_t unk000[0x20];
};

extern const char string_1507[];
extern char string_1508;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_operator_shl_hkOStream_2(void*, const char*);
void* hkOstream_operator_shl_u_int(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void*);

Element* hkgpConvexHull_getPlane(Outer* outer, int index)
{
    Inner* inner = outer->inner;
    if (!inner->flag)
    {
        StringBuilder builder;
        char buffer[0x200];
        hkErrStream_ctor(&builder, buffer, 0x200);
        StringBuilder* result = reinterpret_cast<StringBuilder*>(hkOstream_operator_shl_hkOStream_2(&builder, "No index available ("));
        result = reinterpret_cast<StringBuilder*>(hkOstream_operator_shl_u_int(result, inner->indexValue));
        result = reinterpret_cast<StringBuilder*>(hkOstream_operator_shl_hkOStream_2(result, string_1507));
        if (hkError_messageError(0x79f9d886, buffer, reinterpret_cast<const char*>(&string_1508), 0x166) != 0)
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    return &outer->inner->data[index];
}
}   // namespace ns_hkgpConvexHull_getPlane

// @f4 0x141819440
namespace ns_hkgpConvexHull_getNumVertices {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


int hkgpConvexHull_getNumVertices(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace ns_hkgpConvexHull_getNumVertices

// @f4 0x141819450
namespace ns_hkgpConvexHull_getFirstVertex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* hkgpConvexHull_getFirstVertex(Object* apArg1)
{
    return apArg1->m10->m30;
}
}   // namespace ns_hkgpConvexHull_getFirstVertex

// @f4 0x141819460
namespace ns_hkgpConvexHull_getIndex_hkgpConvexHull_Vertex {
extern char string_1506[];
extern char string_1507[];
extern char string_1508[];

struct hkErrStream {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct hkgpConvexHullImpl {
    uint64_t unk000[0x1e8 / 8];
    int32_t index;
    uint8_t pad1ec[2];
    uint8_t hasIndex;
};

struct hkgpConvexHullResult {
    uint64_t unk00[6];
    uint32_t unk30;
    int32_t result;
};

class hkReferencedObject {};

class hkgpConvexHull_819460 {
public:
    struct Vertex {};

private:
    hkReferencedObject base00;
    uint64_t pad08[1];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

public:
    int getIndex(Vertex const* vertex) const;
};

extern "C" void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
extern "C" hkErrStream* hkOstream_operator_shl_hkOStream_2(hkErrStream* stream, const char* text);
extern "C" hkErrStream* hkOstream_operator_shl_u_int(hkErrStream* stream, uint32_t value);
extern "C" int hkError_messageError(uint32_t id, const char* message, const char* source, int line);
extern "C" void hkErrStream_dtor(hkErrStream* stream);

// src: PC_PDB_2019 0x141819460
int hkgpConvexHull_819460::getIndex(Vertex const* vertex) const
{
    hkgpConvexHullImpl* data = m_data;
    hkgpConvexHullResult* result = (hkgpConvexHullResult*)vertex;
    if (data->hasIndex == 0) {
        hkErrStream stream;
        char buffer[0x200];
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkErrStream* out = hkOstream_operator_shl_hkOStream_2(&stream, string_1506);
        out = hkOstream_operator_shl_u_int(out, (uint32_t)data->index);
        hkOstream_operator_shl_hkOStream_2(out, string_1507);
        if (hkError_messageError(0x79f9d886, buffer, string_1508, 0x166))
            __debugbreak();
        hkErrStream_dtor(&stream);
        return result->result;
    }
    return result->result;
}
}   // namespace ns_hkgpConvexHull_getIndex_hkgpConvexHull_Vertex

// @f4 0x141819520
namespace ns_hkgpConvexHull_getNext_hkgpConvexHull_Vertex {
// src: PC_PDB_2019 0x141819520  hkgpConvexHull::getNext
void* hkgpConvexHull_getNext_hkgpConvexHull_Vertex(void* self, void* vertex)
{
    return *(void**)vertex;
}
}   // namespace ns_hkgpConvexHull_getNext_hkgpConvexHull_Vertex

// @f4 0x141819530
namespace ns_hkgpConvexHull_getPosition {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct Vertex;
    class IUserObject;

    hkVector4f getPosition(const Vertex* vertex) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x141819530
hkVector4f hkgpConvexHull::getPosition(const Vertex* vertex) const
{
    const unsigned char* impl = reinterpret_cast<const unsigned char*>(m_data);
    const hkVector4f& offset = *reinterpret_cast<const hkVector4f*>(impl + 0x110);
    const hkVector4f& scale = *reinterpret_cast<const hkVector4f*>(impl + 0x130);
    const unsigned char* storage = reinterpret_cast<const unsigned char*>(vertex);
    const int* quantized = reinterpret_cast<const int*>(storage + 0x20);
    hkIntVector coordinates;
    coordinates.set(quantized[0], quantized[1], quantized[2], 0);
    hkVector4f position;
    coordinates.convertS32ToF32(position);
    hkVector4f xyz;
    xyz.setXYZ_0(position);
    position.setAddMul(offset, xyz, scale);
    return position;
}
}   // namespace ns_hkgpConvexHull_getPosition

// @f4 0x141819590
namespace ns_hkgpConvexHull_getSourcePosition {
struct V_141819590 { char pad[16]; float v[4]; };
struct Obj { const float* hkgpConvexHull_getSourcePosition(const V_141819590* v) const; };
const float* Obj::hkgpConvexHull_getSourcePosition(const V_141819590* v) const { return v->v; }
}   // namespace ns_hkgpConvexHull_getSourcePosition

// @f4 0x1418195a0
namespace ns_hkgpConvexHull_getNumTriangles {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    int m50; // +0x50
};


int hkgpConvexHull_getNumTriangles(Object* apArg1)
{
    return apArg1->m10->m50;
}
}   // namespace ns_hkgpConvexHull_getNumTriangles

// @f4 0x1418195b0
namespace ns_hkgpConvexHull_getFirstTriangle {
class hkgpConvexHullImpl;

// Havok convex hull builder; only the members this file touches are named.
class hkgpConvexHull
{
public:
    struct Triangle;

    Triangle* getFirstTriangle() const;

    void* m_vtable;              // hkReferencedObject base
    unsigned int m_memSizeAndRefCount;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

// Implementation data: the triangle list head sits at +0x48.
class hkgpConvexHullImpl
{
public:
    char m_pad[0x48];
    hkgpConvexHull::Triangle* m_firstTriangle;
};

// src: PC_PDB_2019 0x1418195b0
// Returns the first triangle of the hull's triangle list.
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
    return m_data->m_firstTriangle;
}
}   // namespace ns_hkgpConvexHull_getFirstTriangle

// @f4 0x1418195c0
namespace ns_hkgpConvexHull_getIndex_hkgpConvexHull_Triangle {
struct hkgpConvexHullImpl {
    uint8_t data[0x1e8];
    uint32_t index;
    uint16_t field1ec;
    uint8_t hasError;
};

struct hkgpConvexHull_8195c0 {
    uint8_t base[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    struct Triangle {
        uint8_t data;
    };

    int getIndex(const Triangle* triangle) const;
};

struct hkErrStream {
    uint8_t data[0x20];
};

extern char string_1507[];
extern char string_1508[];

void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
void hkErrStream_dtor(hkErrStream* stream);
hkErrStream& hkOstream_operator_shl_hkOStream_2(hkErrStream& stream, const char* text);
hkErrStream& hkOstream_operator_shl_u_int(hkErrStream& stream, uint32_t value);
int hkError_messageError(uint32_t code, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x1418195c0
int hkgpConvexHull_8195c0::getIndex(const Triangle* triangle) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (impl->hasError == 0) {
        hkErrStream stream;
        char buffer[0x200];
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkErrStream& out = hkOstream_operator_shl_hkOStream_2(stream, "No index available (");
        hkErrStream& out2 = hkOstream_operator_shl_u_int(out, impl->index);
        hkOstream_operator_shl_hkOStream_2(out2, string_1507);
        if (hkError_messageError(0x79f9d886, buffer, string_1508, 0x166) != 0)
            __debugbreak();
        hkErrStream_dtor(&stream);
    }
    return *(const int*)((const uint8_t*)triangle + 0x64);
}
}   // namespace ns_hkgpConvexHull_getIndex_hkgpConvexHull_Triangle

// @f4 0x141819680
namespace ns_hkgpConvexHull_getNext_hkgpConvexHull_Triangle {
// src: PC_PDB_2019 0x141819680  hkgpConvexHull::getNext
void* hkgpConvexHull_getNext_hkgpConvexHull_Triangle(void* self, void* triangle)
{
    return *(void**)triangle;
}
}   // namespace ns_hkgpConvexHull_getNext_hkgpConvexHull_Triangle

// @f4 0x141819690
namespace ns_hkgpConvexHull_getPlaneIndex {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x1e8];
    int m1e8;
    uint8_t pad1ec[0x2];
    uint8_t m1ee;
};

struct Object3
{
    uint8_t pad0[0x58];
    int m58;
};

extern "C" char string_1507[];
extern "C" char string_1508[];
extern "C" int hkError_messageError(int, void*, const char*, int);
extern "C" void hkErrStream_ctor(void*, void*, int);
extern "C" void hkErrStream_dtor(void*);
extern "C" void* hkOstream_operator_shl_hkOStream_2(void*, const char*);
extern "C" void* hkOstream_operator_shl_u_int(void*, int);

int hkgpConvexHull_getPlaneIndex(Object* apArg1, Object3* apArg2)
{
    unsigned char tmp[512];
    unsigned char tmp2[32];

    if (apArg1->m10->m1ee == 0)
    {
        Object2* value = apArg1->m10;
        hkErrStream_ctor(tmp2, tmp, 0x200);
        void* result2 = hkOstream_operator_shl_hkOStream_2(tmp2, "No index available (");
        void* result3 = hkOstream_operator_shl_u_int(result2, value->m1e8);
        hkOstream_operator_shl_hkOStream_2(result3, string_1507);
        int result5 = hkError_messageError(0x79f9d886, tmp, string_1508, 0x166);
        if (result5 != 0)
            __debugbreak();
        hkErrStream_dtor(tmp2);
    }

    return apArg2->m58;
}
}   // namespace ns_hkgpConvexHull_getPlaneIndex

// @f4 0x141819750
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHull_getPlaneEquation {
// Use the Havok constants referenced by this translation unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkgpConvexHull
{
public:
    struct Vertex;
    struct Triangle;

    Vertex* getVertex(const Triangle* triangle, int corner) const;
    const hkVector4f& getSourcePosition(const Vertex* vertex) const;
    hkVector4f getPlaneEquation(const Triangle* triangle) const;
};

// src: PC_PDB_2019 0x141819750
hkVector4f hkgpConvexHull::getPlaneEquation(const Triangle* triangle) const
{
    hkVector4f origin = getSourcePosition(getVertex(triangle, 0));
    hkVector4f edgeA;
    edgeA.setSub(getSourcePosition(getVertex(triangle, 1)), origin);
    hkVector4f edgeB;
    edgeB.setSub(getSourcePosition(getVertex(triangle, 2)), origin);

    const int yzxw = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 a = edgeA.m_quad;
    const __m128 b = edgeB.m_quad;
    const __m128 forward = _mm_mul_ps(_mm_shuffle_ps(b, b, yzxw), a);
    const __m128 reverse = _mm_mul_ps(_mm_shuffle_ps(a, a, yzxw), b);
    const __m128 cross = _mm_sub_ps(forward, reverse);
    hkVector4f plane;
    plane.m_quad = _mm_shuffle_ps(cross, cross, yzxw);
    plane.normalize<3>();

    origin.mul(plane);
    const hkSimdFloat32 offset = -origin.horizontalAdd<3>();
    plane.setXYZ_W(plane, offset);
    return plane;
}
}   // namespace ns_hkgpConvexHull_getPlaneEquation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418198a0
namespace ns_hkgpConvexHull_getVertex {
class hkgpConvexHull
{
public:
    struct Triangle;
    struct Vertex;

    Vertex* getVertex(const Triangle* triangle, int index) const;
};

// The implementation's triangle behind the public handle: list links, then its three corner vertices.
struct hkgpConvexHullTriangle
{
    hkgpConvexHullTriangle* m_prev;
    hkgpConvexHullTriangle* m_next;
    hkgpConvexHull::Vertex* m_vertices[3];
};

// src: PC_PDB_2019 0x1418198a0
// Corner `index` (0-2) of a hull triangle.
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
    return reinterpret_cast<const hkgpConvexHullTriangle*>(triangle)->m_vertices[index];
}
}   // namespace ns_hkgpConvexHull_getVertex

// @f4 0x1418198b0
namespace ns_hkgpConvexHull_getNeighbour {
struct UnkObject {
    uint8_t unk00[0x28];
    uint64_t entries[1];
};

uint64_t hkgpConvexHull_getNeighbour(UnkObject* unused, UnkObject* obj, int index)
{
    return obj->entries[index] & 0xfffffffffffffffcULL;
}
}   // namespace ns_hkgpConvexHull_getNeighbour

// @f4 0x1418198d0
namespace ns_hkgpConvexHull_getWidth {
class hkVector4f
{
public:
    template <int I> void zeroComponent();
    __m128 m_quad;
};

template <>
inline void hkVector4f::zeroComponent<3>()
{
    m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
}

class hkSimdFloat32
{
public:
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& other) : m_real(other.m_real) {}
    hkSimdFloat32 operator-(const hkSimdFloat32& r) const
    {
        hkSimdFloat32 out;
        out.m_real = _mm_sub_ps(m_real, r.m_real);
        return out;
    }
    __m128 m_real;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_a;
    int m_b;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getWidth(const hkVector4f& direction) const;
};

// src: PC_PDB_2019 0x1418198d0
hkSimdFloat32 hkgpConvexHull::getWidth(const hkVector4f& direction) const
{
    hkVector4f plane = direction;
    plane.zeroComponent<3>();
    return getMaximumDistanceFromPlane(plane) - getMinimumDistanceFromPlane(plane);
}
}   // namespace ns_hkgpConvexHull_getWidth

// @f4 0x141819940
namespace ns_hkgpConvexHull_getMinWidth {
// src: PC_PDB_2019 0x141819940

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    void getWidthBounds(hkSimdFloat32& minWidth, hkSimdFloat32& maxWidth) const;
    hkSimdFloat32 getMaxWidth() const;
};

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    hkSimdFloat32 widths[2];
    getWidthBounds(widths[0], widths[1]);
    return widths[0];
}
}   // namespace ns_hkgpConvexHull_getMinWidth

// @f4 0x141819970
namespace ns_hkgpConvexHull_getMaxWidth {
// src: PC_PDB_2019 0x141819970
struct hkSimdFloat32
{
    __m128 v;
};

class hkgpConvexHull
{
public:
    hkSimdFloat32 getMaxWidth() const;

private:
    void* f00;
    void* f08;
    void* m_data;
    void* m_userData;
    void* m_userObject;
};

extern "C" void hkgpConvexHull_getWidthBounds(const hkgpConvexHull* self, hkSimdFloat32* out1, hkSimdFloat32* out2);

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    struct Both { hkSimdFloat32 a; hkSimdFloat32 b; } cells;
    hkgpConvexHull_getWidthBounds(this, &cells.a, &cells.b);
    hkSimdFloat32 result;
    __m128 f = _mm_load_ps((const float*)&cells.b.v);
    _mm_store_si128((__m128i*)&result.v, _mm_castps_si128(f));
    return result;
}
}   // namespace ns_hkgpConvexHull_getMaxWidth

// @f4 0x1418199a0
namespace ns_hkgpConvexHull_getWidthBounds {
struct Obj;

void hkgpConvexHull_getOrientedBoundingBox(Obj* obj, __m128* out, __m128* scratch);
int hkgpConvexHull_getDimensions(Obj* obj);

extern float hkVector4fComparison_maskToComparison_hkgpConvexHull[];

static inline __m128 ReduceFirst(__m128 value, __m128 mask)
{
    __m128 masked = _mm_and_ps(value, mask);
    return _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
}

static inline __m128 ReduceTail(__m128 value)
{
    return _mm_or_ps(_mm_shuffle_ps(value, value, 0xb1), value);
}

void hkgpConvexHull_getWidthBounds(Obj* obj, __m128* minOut, __m128* maxOut)
{
    __m128 local = _mm_setzero_ps();
    __m128 scratch[4];
    hkgpConvexHull_getOrientedBoundingBox(obj, &local, scratch);
    __m128 mask = local;

    __m128 initial = _mm_shuffle_ps(mask, mask, 0);
    *minOut = initial;
    *maxOut = initial;

    for (int i = 1; i < hkgpConvexHull_getDimensions(obj); ++i)
    {
        int index = (1 << i) * 4;

        __m128 t = ReduceFirst(_mm_load_ps(&hkVector4fComparison_maskToComparison_hkgpConvexHull[index]), mask);
        __m128 currentMin = *minOut;
        __m128 h = ReduceTail(t);
        *minOut = _mm_min_ps(currentMin, h);

        __m128 t2 = ReduceFirst(_mm_load_ps(&hkVector4fComparison_maskToComparison_hkgpConvexHull[index]), mask);
        __m128 h2 = ReduceTail(t2);
        __m128 currentMax = *maxOut;
        *maxOut = _mm_max_ps(currentMax, h2);
    }
}
}   // namespace ns_hkgpConvexHull_getWidthBounds

// @f4 0x141819ab0
namespace ns_hkgpConvexHull_getMinimumDistanceFromPlane {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkReferencedObject
{
public:
    int m_pad[4];
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    void getSupportingVertex(hkVector4f const& direction, hkVector4f& vertexOut) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(hkVector4f const& plane) const;
};

// src: PC_PDB_2019 0x141819ab0
hkSimdFloat32 hkgpConvexHull::getMinimumDistanceFromPlane(hkVector4f const& plane) const
{
    hkVector4f sv;
    sv.m_quad = _mm_setzero_ps();

    hkVector4f dir;
    dir.m_quad = _mm_xor_ps(plane.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));

    getSupportingVertex(dir, sv);

    __m128 prod = _mm_mul_ps(sv.m_quad, plane.m_quad);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55),
                                                  _mm_shuffle_ps(prod, prod, 0x00)),
                                       _mm_shuffle_ps(prod, prod, 0xaa)),
                            _mm_shuffle_ps(plane.m_quad, plane.m_quad, 0xff));

    hkSimdFloat32 distance;
    distance.m_real = sum;
    return distance;
}
}   // namespace ns_hkgpConvexHull_getMinimumDistanceFromPlane

// @f4 0x141819b40
namespace ns_hkgpConvexHull_getMaximumDistanceFromPlane {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkVector4f
{
public:
    __m128 unknown000;
};

class hkSimdFloat32
{
public:
    __m128 unknown000;
};

class hkgpConvexHull
{
public:
    void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertex) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f& plane) const;
};

hkSimdFloat32 hkgpConvexHull::getMaximumDistanceFromPlane(const hkVector4f& plane) const
{
    hkVector4f vertex;
    vertex.unknown000 = _mm_setzero_ps();
    getSupportingVertex(plane, vertex);
    __m128 product = _mm_mul_ps(plane.unknown000, vertex.unknown000);
    __m128 y = _mm_shuffle_ps(product, product, 0x55);
    __m128 x = _mm_shuffle_ps(product, product, 0x00);
    __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    __m128 w = _mm_shuffle_ps(plane.unknown000, plane.unknown000, 0xff);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
    hkSimdFloat32 result;
    result.unknown000 = sum;
    return result;
}
}   // namespace ns_hkgpConvexHull_getMaximumDistanceFromPlane

// @f4 0x141819f20
namespace ns_hkgpConvexHull_getCentroid {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsSource(void*);

void hkgpConvexHull_getCentroid(Object* apArg1)
{
    hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsSource(apArg1->m10);
}
}   // namespace ns_hkgpConvexHull_getCentroid

// @f4 0x141819f30
namespace ns_hkgpConvexHull_getEdgeLengths {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getEdgeLengths(void*, void*);

void* hkgpConvexHull_getEdgeLengths(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_getEdgeLengths(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_getEdgeLengths

// @f4 0x141819f60
namespace ns_hkgpConvexHull_getSphericity {
// src: PC_PDB_2019 0x141819f60
extern float real_3f2aaaab;
extern float real_409ac050;

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    hkSimdFloat32 getSphericity() const;
};

__forceinline __m128 splat(float value)
{
    __m128 v = _mm_load_ss(&value);
    return _mm_shuffle_ps(v, v, 0);
}

hkSimdFloat32 hkgpConvexHull::getSphericity() const
{
    float power = powf(getVolume().m_real.m128_f32[0], real_3f2aaaab);
    hkSimdFloat32 result;
    result.m_real = _mm_mul_ps(splat(real_409ac050), splat(power));
    result.m_real = _mm_div_ps(result.m_real, getSurfaceArea().m_real);
    return result;
}
}   // namespace ns_hkgpConvexHull_getSphericity

// @f4 0x141819ff0
namespace ns_hkgpConvexHull_getVolume {
extern "C" const char string_1509[];
extern char string_1510;
extern char string_1508;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_operator_shl_hkOStream_2(void*, const char*);
void* hkOstream_operator_shl_u_int(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void* builder);

struct MassState
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    float mass[4];
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint32_t unk1e8;
    bool valid;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    MassState* state;
};

struct Vector4
{
    __m128i value;
};

struct LogLocals
{
    char builder[0x20];
    char message[0x200];
};

Vector4* hkgpConvexHull_getVolume(SourceObject* object, Vector4* out)
{
    MassState* state = object->state;
    if (!state->valid)
    {
        LogLocals locals;
        hkErrStream_ctor(locals.builder, locals.message, 0x200);
        char* text = reinterpret_cast<char*>(hkOstream_operator_shl_hkOStream_2(locals.builder, string_1509));
        text = reinterpret_cast<char*>(hkOstream_operator_shl_u_int(text, state->unk1e8));
        reinterpret_cast<char*>(hkOstream_operator_shl_hkOStream_2(text, reinterpret_cast<const char*>(&string_1510)));
        if (hkError_messageError(0x79f9d887, locals.message, reinterpret_cast<const char*>(&string_1508), 0x16e) != 0)
            __debugbreak();
        hkErrStream_dtor(locals.builder);
    }
    out->value = _mm_castps_si128(_mm_load_ps(object->state->mass));
    return out;
}
}   // namespace ns_hkgpConvexHull_getVolume

// @f4 0x14181a0b0
namespace ns_hkgpConvexHull_getSurfaceArea {
extern "C" char string_1509;
extern "C" char string_1510;
extern "C" char string_1508;

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void hkErrStream_ctor(MessageBuilder* builder, char* buffer, uint32_t size);
extern "C" MessageBuilder* hkOstream_operator_shl_hkOStream_2(MessageBuilder* builder, const char* text);
extern "C" MessageBuilder* hkOstream_operator_shl_u_int(MessageBuilder* builder, uint32_t value);
extern "C" int hkError_messageError(uint32_t code, char* buffer, const char* source, uint32_t line);
extern "C" void hkErrStream_dtor(MessageBuilder* builder);

struct Vector
{
    __m128i data;
};

struct Inner
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    __m128 velocity;
    uint64_t unk1e0;
    uint32_t massValue;
    uint8_t hasMass;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;
};

Vector* hkgpConvexHull_getSurfaceArea(Outer* object, Vector* out)
{
    Inner* inner = object->inner;
    if (!inner->hasMass)
    {
        char buffer[0x200];
        MessageBuilder builder;
        hkErrStream_ctor(&builder, buffer, 0x200);
        MessageBuilder* part = hkOstream_operator_shl_hkOStream_2(&builder, &string_1509);
        part = hkOstream_operator_shl_u_int(part, inner->massValue);
        hkOstream_operator_shl_hkOStream_2(part, &string_1510);
        if (hkError_messageError(0x79f9d887, buffer, &string_1508, 0x16e) != 0)
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    __m128 loaded = _mm_load_ps(reinterpret_cast<const float*>(&object->inner->velocity));
    out->data = _mm_castps_si128(loaded);
    return out;
}
}   // namespace ns_hkgpConvexHull_getSurfaceArea

// @f4 0x14181a270
namespace ns_hkgpConvexHull_getWorldInertia {
extern char string_1510;
extern char string_1508;

void hkErrStream_ctor(void* builder, void* buffer, uint32_t size);
void* hkOstream_operator_shl_hkOStream_2(void* builder, const char* text);
void* hkOstream_operator_shl_u_int(void* builder, uint32_t value);
uint32_t hkError_messageError(uint32_t id, void* buffer, const void* data, uint32_t length);
void hkErrStream_dtor(void* builder);

struct MassData
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint32_t unk1e8;
    uint8_t unk1ec;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    MassData* massData;
};

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct MessageFrame
{
    MessageBuilder builder;
    uint8_t buffer[0x200];
};

void* hkgpConvexHull_getWorldInertia(Object* object)
{
    MassData* massData = object->massData;
    if (massData->unk1ec == 0)
    {
        MessageFrame frame;
        hkErrStream_ctor(&frame.builder, &frame.buffer, 0x200);
        void* result = hkOstream_operator_shl_hkOStream_2(&frame.builder, "No mass properties available (");
        result = hkOstream_operator_shl_u_int(result, massData->unk1e8);
        hkOstream_operator_shl_hkOStream_2(result, &string_1510);
        if (hkError_messageError(0x79f9d887, &frame.buffer, &string_1508, 0x16e))
            __debugbreak();
        hkErrStream_dtor(&frame.builder);
    }
    return &object->massData->unk190;
}
}   // namespace ns_hkgpConvexHull_getWorldInertia

// @f4 0x14181a320
namespace ns_hkgpConvexHull_getCenterOfMass {
struct PhysicsObject
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t result;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    int unk1E8;
    uint8_t flag1EC;
};

struct MainObject
{
    uint64_t unk00;
    uint64_t unk08;
    PhysicsObject* physics;
};

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Locals
{
    MessageBuilder builder;
    char buffer[512];
};

extern char string_1510;
extern char string_1508;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_operator_shl_hkOStream_2(void*, const char*);
void* hkOstream_operator_shl_u_int(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void* builder);

void* hkgpConvexHull_getCenterOfMass(MainObject* mainObj)
{
    PhysicsObject* physics = mainObj->physics;
    if (!physics->flag1EC)
    {
        Locals locals;
        hkErrStream_ctor(&locals.builder, locals.buffer, 0x200);
        MessageBuilder* builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_hkOStream_2(&locals.builder, "No mass properties available ("));
        builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_u_int(builder, physics->unk1E8));
        reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_hkOStream_2(builder, reinterpret_cast<const char*>(&string_1510)));
        if (hkError_messageError(0x79f9d887, locals.buffer, reinterpret_cast<const char*>(&string_1508), 0x16E) != 0)
            __debugbreak();
        hkErrStream_dtor(&locals.builder);
    }
    return &mainObj->physics->result;
}
}   // namespace ns_hkgpConvexHull_getCenterOfMass

// @f4 0x14181a7a0
namespace ns_hkgpConvexHull_getBestProjectionPlane {
extern unsigned char lambda_1472f570_operator_call_helper[];
extern const __m128 hkVector4fComparison_maskToComparison_28_hkgpConvexHull;
extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;

// hkgpConvexHullImpl: layout from PC_PDB_2019 (fields used by this function only)
struct hkgpConvexHullImpl_14181a7a0
{
    unsigned char reserved[0xf0];
    __m128i m_projectionAxis;
    hkQuadFloat32 m_projectionPlane;
    unsigned char reserved2[0xd0];
    unsigned int m_dimensions;
};

// src: PC_PDB_2019 0x14181a7a0
class hkgpConvexHull
{
public:
    unsigned char reserved[0x10];
    hkgpConvexHullImpl_14181a7a0* m_data;

    hkVector4f getBestProjectionPlane() const;
};

void hkgpConvexHull_getOrientedBoundingBox(const hkgpConvexHull* hull, hkVector4f* extents, hkTransformf* transform);

hkVector4f hkgpConvexHull::getBestProjectionPlane() const
{
    const hkgpConvexHull* hull = this;
    hkVector4f ret;
    __m128i* result = reinterpret_cast<__m128i*>(&ret);
    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(reinterpret_cast<float*>(result), zero);

    hkgpConvexHullImpl_14181a7a0* data = hull->m_data;
    unsigned int mode = data->m_dimensions;

    switch (mode)
    {
    case 1:
    {
        __m128i v = data->m_projectionAxis;
        __m128 squared = _mm_castsi128_ps(v);
        __m128 x = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(v, 4), 4));
        squared = _mm_mul_ps(squared, squared);
        __m128 sqA = _mm_shuffle_ps(squared, squared, 0x55);
        __m128 sqB = _mm_shuffle_ps(squared, squared, 0x00);
        __m128 sumA = _mm_add_ps(sqA, sqB);

        __m128 other = _mm_shuffle_ps(x, x, 0xce);
        __m128 signVec = _mm_shuffle_ps(x, x, 0xf1);

        __m128 otherSq = _mm_mul_ps(other, other);
        __m128 t1 = _mm_shuffle_ps(otherSq, otherSq, 0x4e);
        __m128 t2 = _mm_add_ps(t1, otherSq);
        __m128 t3 = _mm_shuffle_ps(t2, t2, 0xb1);
        __m128 sumB = _mm_add_ps(t3, t2);

        __m128 cmp = _mm_cmplt_ps(sumA, sumB);
        __m128 signBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        __m128 selected = _mm_or_ps(
            _mm_andnot_ps(cmp, _mm_xor_ps(signVec, signBit)),
            _mm_and_ps(_mm_xor_ps(signBit, other), cmp));

        __m128 selSq = _mm_mul_ps(selected, selected);
        __m128 s0 = _mm_shuffle_ps(selSq, selSq, 0x00);
        __m128 s1 = _mm_shuffle_ps(selSq, selSq, 0x55);
        __m128 s2 = _mm_shuffle_ps(selSq, selSq, 0xaa);
        __m128 lenSq = _mm_add_ps(_mm_add_ps(s1, s0), s2);

        __m128 negative = _mm_sub_ps(zero, lenSq);
        __m128 inv = _mm_rsqrt_ps(lenSq);
        __m128 nonPositive = _mm_cmple_ps(lenSq, zero);
        __m128 positive = _mm_cmplt_ps(negative, zero);

        __m128 prod = _mm_mul_ps(_mm_mul_ps(inv, lenSq), inv);
        __m128 halfInv = _mm_mul_ps(inv, hkMath_hkSse_floatHalf);
        __m128 refined = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, prod), halfInv);

        __m128 normalized = _mm_andnot_ps(nonPositive, refined);
        normalized = _mm_mul_ps(normalized, selected);
        normalized = _mm_and_ps(normalized, positive);
        __m128 unchanged = _mm_andnot_ps(positive, selected);
        _mm_store_ps(reinterpret_cast<float*>(result), _mm_or_ps(normalized, unchanged));
    }
        break;
    case 2:
    {
        _mm_store_ps(reinterpret_cast<float*>(result), data->m_projectionPlane);
        break;
    }
    case 3:
    {
        hkVector4f extents;
        hkTransformf transform;
        extents.m_quad = zero;
        hkgpConvexHull_getOrientedBoundingBox(hull, &extents, &transform);

        __m128 e = extents.m_quad;
        __m128 e1 = _mm_shuffle_ps(e, e, 0x55);
        __m128 e0 = _mm_shuffle_ps(e, e, 0x00);
        __m128 e2 = _mm_shuffle_ps(e, e, 0xaa);
        __m128 minA = _mm_min_ps(e1, e0);
        __m128 minB = _mm_min_ps(e2, minA);
        __m128 cmpe = _mm_and_ps(_mm_cmple_ps(e, minB), hkVector4fComparison_maskToComparison_28_hkgpConvexHull);
        int planeIndex = _mm_movemask_ps(cmpe);
        planeIndex = lambda_1472f570_operator_call_helper[0x2dcab80 + planeIndex];
        planeIndex += planeIndex;
        __m128 planeVec = *reinterpret_cast<const __m128*>(lambda_1472f570_operator_call_helper + 0x3828620 + planeIndex * 8);

        __m128 p1 = _mm_shuffle_ps(planeVec, planeVec, 0x55);
        __m128 p0 = _mm_shuffle_ps(planeVec, planeVec, 0x00);
        __m128 p2 = _mm_shuffle_ps(planeVec, planeVec, 0xaa);
        __m128 projected = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(p1, transform.getRotation().getColumn(1).m_quad),
                       _mm_mul_ps(p0, transform.getRotation().getColumn(0).m_quad)),
            _mm_mul_ps(p2, transform.getRotation().getColumn(2).m_quad));
        _mm_store_ps(reinterpret_cast<float*>(result), projected);
        break;
    }
    }

    __m128i out = _mm_load_si128(result);
    out = _mm_srli_si128(_mm_slli_si128(out, 4), 4);
    _mm_store_ps(reinterpret_cast<float*>(result), _mm_castsi128_ps(out));
    return ret;
}
}   // namespace ns_hkgpConvexHull_getBestProjectionPlane

// @f4 0x14181a990
namespace ns_hkgpConvexHull_computeLocalTransform {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col[3];
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkgpConvexHullImpl {
public:
    char m_pad0[0x140];
    hkTransformf m_localTransform;
    char m_pad1[0x1e8 - 0x180];
    unsigned int m_massPropertyCount;
    char m_hasMassProperties;
};

class hkgpConvexHull {
public:
    void computeLocalTransform(hkTransformf& localTransform) const;

    char m_pad0[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

void hkErrStream_ctor(void* self, void* buffer, int size);
void* hkOstream_operator_shl_hkOStream_2(void* self, char const* text);
void* hkOstream_operator_shl_u_int(void* self, unsigned int value);
int hkError_messageError(int id, char const* message, char const* file, int line);
void hkErrStream_dtor(void* self);

extern char string_1510;
extern char string_1508;

// src: PC_PDB_2019 0x14181a990
void hkgpConvexHull::computeLocalTransform(hkTransformf& localTransform) const
{
    hkgpConvexHullImpl* data = m_data;
    if (data->m_hasMassProperties == 0) {
        char buffer[0x200];
        char stream[0x20];
        hkErrStream_ctor(stream, buffer, 0x200);
        void* os = hkOstream_operator_shl_hkOStream_2(stream, "No mass properties available (");
        os = hkOstream_operator_shl_u_int(os, data->m_massPropertyCount);
        os = hkOstream_operator_shl_hkOStream_2(os, &string_1510);
        if (hkError_messageError(0x79f9d887, buffer, &string_1508, 0x16e))
            __debugbreak();
        hkErrStream_dtor(stream);
    }
    localTransform = m_data->m_localTransform;
}
}   // namespace ns_hkgpConvexHull_computeLocalTransform

// @f4 0x14181ad80
namespace ns_hkgpConvexHull_classify {
class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    enum Side { COPLANAR, POSITIVE, NEGATIVE, CROSSING };
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    class IUserObject* m_userObject;
    Side classify(const hkVector4f& plane, float thickness, float* boundsR) const;
};
class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        HullVertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct List { void* m_allocator; HullVertex* m_first; int m_size; };
    struct Mesh : hkReferencedObject { List m_vertices, m_triangles; };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
};
// src: PC_PDB_2019 0x14181ad80
hkgpConvexHull::Side hkgpConvexHull::classify(const hkVector4f& plane, float thickness, float* boundsR) const {
    Side side;
    int negative = 0, positive = 0;
    hkSimdFloat32 tolerance; tolerance.setFromFloat(thickness);
    hkSimdFloat32 minimum, maximum;
    minimum.setZero(); maximum.setZero();
hkgpConvexHullImpl::HullVertex* vertex = m_data->m_mesh.m_vertices.m_first;
    if (vertex) {
        do {
            hkSimdFloat32 distance = plane.dot4xyz1(vertex->m_source);
            if (!vertex->m_prev) { minimum = distance; maximum = distance; }
            else { minimum.setMin(distance, minimum); maximum.setMax(distance, maximum); }
            hkSimdFloat32 magnitude; magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) vertex->m_scratch = 0;
            else {
                vertex->m_scratch = distance.getReal();
                if (distance.isGreaterZero()) ++positive; else ++negative;
            }
            vertex = vertex->m_next;
        } while (vertex);
    }
    if (positive && negative) side = CROSSING;
    else if (negative > positive) side = NEGATIVE;
    else if (positive) side = POSITIVE;
    else side = COPLANAR;
    minimum.store<1>(boundsR); maximum.store<1>(boundsR + 1);
    return side;
}
}   // namespace ns_hkgpConvexHull_classify

// @f4 0x14181ae80
namespace ns_hkgpConvexHull_splitByPlane {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource(void*);

void hkgpConvexHull_splitByPlane(Object* apArg1)
{
    hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource(apArg1->m10);
}
}   // namespace ns_hkgpConvexHull_splitByPlane

// @f4 0x14181ae90
namespace ns_hkgpConvexHull_subdivide {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    class IUserObject;

    enum Side
    {
        CROSSING = 3
    };

    virtual ~hkgpConvexHull();
    hkgpConvexHull* clone() const;
    hkResult buildMassProperties();
    hkVector4f getMajorPlane() const;
    Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** front, hkgpConvexHull** back, float thickness) const;
    void subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output, float thickness) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x14181ae90
void hkgpConvexHull::subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output,
                              float thickness) const
{
    output.clear();
    output.pushBack(clone());
    for (int pass = 0; pass < recursions; ++pass) {
        const int count = output.getSize();
        for (int i = 0; i < count; ++i) {
            hkgpConvexHull* hull = output[i];
            hkgpConvexHull* pieces[2];
            hull->buildMassProperties();
            if (hull->splitByPlane(hull->getMajorPlane(), &pieces[0], &pieces[1], thickness) == CROSSING) {
                hkgpConvexHull* front = pieces[0];
                hkgpConvexHull* back = pieces[1];
                if (front && back) {
                    output.pushBack(front);
                    output.pushBack(back);
                    output.removeAt(i);
                    delete hull;
                } else {
                    delete front;
                    delete back;
                }
            }
        }
    }
}
}   // namespace ns_hkgpConvexHull_subdivide

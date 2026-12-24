// Functions of Umbra/Umbra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <cmath>
#include <math.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <algorithm>

// @f4 0x1428a9af0
namespace ns_Umbra_ArrayMapper_scalar_deleting_dtor {
void Umbra_ArrayMapper_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Umbra_ArrayMapper_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_ArrayMapper_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Umbra_ArrayMapper_scalar_deleting_dtor

// @f4 0x1428a9b20
namespace ns_Umbra_DepthFirstRegionFinder_scalar_deleting_dtor {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class DepthFirstRegionFinder
{
 public:
    ~DepthFirstRegionFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[8];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad80[0x13938 - 0x80];
    int* m_stack;
};

inline DepthFirstRegionFinder::~DepthFirstRegionFinder()
{
    if (m_stack)
        m_query->getAllocator()->deallocate((char*)m_stack - 16);
}

template <class T> void callDestructor(T* object)
{
    object->~T();
}

// src: PDB 1.10.155 0x1428a9b20 (Umbra::DepthFirstRegionFinder scalar deleting destructor ??_G, which the compiler emits beside
// this explicit destructor call of Umbra::callDestructor<Umbra::DepthFirstRegionFinder>)
template void callDestructor<DepthFirstRegionFinder>(DepthFirstRegionFinder* object);
}
}   // namespace ns_Umbra_DepthFirstRegionFinder_scalar_deleting_dtor

// @f4 0x1428a9b90
namespace ns_Umbra_LineSegmentFinder_scalar_deleting_dtor {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class LineSegmentFinder
{
 public:
    ~LineSegmentFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[0x1040 - 8];
    void* m_buffer;
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad10b8[0x10e0 - 0x10b8];
    ArrayMapper m_mapperC;
};

inline LineSegmentFinder::~LineSegmentFinder()
{
    m_query->getAllocator()->deallocate(m_buffer);
}

template <class T> void callDestructorLSF(T* object)
{
    object->~T();
}

// src: PDB 1.10.155 0x1428a9b90 (Umbra::LineSegmentFinder scalar deleting destructor ??_G, which the compiler emits beside this
// explicit destructor call of Umbra::callDestructorLSF<Umbra::LineSegmentFinder>)
template void callDestructorLSF<LineSegmentFinder>(LineSegmentFinder* object);
}
}   // namespace ns_Umbra_LineSegmentFinder_scalar_deleting_dtor

// @f4 0x1428a9c10
namespace ns_Umbra_PathFinder_scalar_deleting_dtor {
void Umbra_PathFinder_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Umbra_PathFinder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_PathFinder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Umbra_PathFinder_scalar_deleting_dtor

// @f4 0x1428a9c40
namespace ns_Umbra_PortalCuller_scalar_deleting_dtor {
void Umbra_PortalCuller_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Umbra_PortalCuller_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_PortalCuller_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Umbra_PortalCuller_scalar_deleting_dtor

// @f4 0x1428a9c70
namespace ns_Umbra_PortalRayTracer_scalar_deleting_dtor {
void Umbra_PortalRayTracer_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Umbra_PortalRayTracer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_PortalRayTracer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Umbra_PortalRayTracer_scalar_deleting_dtor

// @f4 0x1428a9ca0
namespace ns_Umbra_RegionFinder_scalar_deleting_dtor {
void Umbra_RegionFinder_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Umbra_RegionFinder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Umbra_RegionFinder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Umbra_RegionFinder_scalar_deleting_dtor

// @f4 0x1428a9ce0
namespace ns_Umbra_SIMDClamp32 {
extern __m128i xmm_0000000000000000ffffffffffffffff;

// src: reasoned interpretation of the signed extrema and selection mask.
__m128i Umbra_SIMDClamp32(const __m128i& left, const __m128i& right)
{
    const __m128i leftValues = left;
    const __m128i rightValues = right;
    const __m128i maximumMask = xmm_0000000000000000ffffffffffffffff;
    const __m128i leftGreater = _mm_cmpgt_epi32(leftValues, rightValues);
    const __m128i minima = _mm_or_si128(_mm_and_si128(leftGreater, rightValues),
                                       _mm_andnot_si128(leftGreater, leftValues));
    const __m128 minimaSelected = _mm_andnot_ps(_mm_castsi128_ps(_mm_setr_epi32(-1, -1, 0, 0)),
                                                _mm_castsi128_ps(minima));
    const __m128i maxima = _mm_or_si128(_mm_andnot_si128(leftGreater, rightValues),
                                       _mm_and_si128(leftGreater, leftValues));
    const __m128 maximaSelected = _mm_and_ps(_mm_castsi128_ps(maxima), _mm_castsi128_ps(maximumMask));
    return _mm_castps_si128(_mm_or_ps(maximaSelected, minimaSelected));
}
}   // namespace ns_Umbra_SIMDClamp32

// @f4 0x1428a9da0
namespace ns_Umbra_SIMDLoad {
// Packs four 32-bit values into a vector.
__m128 Umbra_SIMDLoad(uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
    __declspec(align(16)) uint32_t values[4];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
    return *reinterpret_cast<__m128*>(values);
}
}   // namespace ns_Umbra_SIMDLoad

// @f4 0x1428a9e10
namespace ns_Umbra_SIMDLoadW1 {
extern float real_3f800000;
union Vector {
    float f[4];
    __m128 v;
};

// The point (x, y, z, 1) as a vector.
__m128 Umbra_SIMDLoadW1(const float* point)
{
    Vector result;
    result.f[0] = point[0];
    result.f[1] = point[1];
    result.f[2] = point[2];
    result.f[3] = real_3f800000;
    return result.v;
}
}   // namespace ns_Umbra_SIMDLoadW1

// @f4 0x1428b2a30
namespace ns_Umbra_max {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float x;
    float y;
    float z;
};

class Math
{
 public:
    template <class T> static const T& max2(const T& a, const T& b)
    {
        return a >= b ? a : b;
    }
};

// src: PDB 1.10.155 0x1428b2a30 (Umbra::max(const Vector3&, const Vector3&))
Vector3 max(const Vector3& a, const Vector3& b)
{
    return Vector3(Math::max2(a.x, b.x), Math::max2(a.y, b.y), Math::max2(a.z, b.z));
}
}
}   // namespace ns_Umbra_max

// @f4 0x1428b2a90
namespace ns_Umbra_min {
struct Vec3f {
    float x;
    float y;
    float z;
};

// Componentwise minimum of two 3-float vectors, returned by value.
Vec3f Umbra_min(const Vec3f* a, const Vec3f* b)
{
    Vec3f r;
    const float* bx = &b->x;
    const float* by = &b->y;
    const float* bz = &b->z;
    const float* ax = &a->x;
    const float* ay = &a->y;
    const float* az = &a->z;
    const float* px = (*bx >= *ax) ? ax : bx;
    const float* py = (*by >= *ay) ? ay : by;
    const float* pz = (*bz >= *az) ? az : bz;
    r.x = *px;
    r.y = *py;
    r.z = *pz;
    return r;
}
}   // namespace ns_Umbra_min

// @f4 0x1428b2d10
namespace ns_Umbra_normalize_Umbra_Vector3 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    Vector3 operator*(float s) const
    {
        return Vector3(x * s, y * s, z * s);
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 0x1428b2d10 (Umbra::normalize(const Vector3&))
Vector3 normalize(const Vector3& v)
{
    return v * (1.0f / v.length());
}
}
}   // namespace ns_Umbra_normalize_Umbra_Vector3

// @f4 0x1428fbc80
namespace ns_Umbra_operator_sub {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

// a - b.
Vector4 Umbra_operator_sub(const Vector4& a, const Vector4& b) {
    Vector4 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    result.w = a.w - b.w;
    return result;
}
}   // namespace ns_Umbra_operator_sub

// @f4 0x1428fbcd0
namespace ns_Umbra_operator_add {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

Vector4 Umbra_operator_add(const Vector4& left, const Vector4& right)
{
    Vector4 sum = {
        left.x + right.x,
        left.y + right.y,
        left.z + right.z,
        left.w + right.w
    };
    return sum;
}
}   // namespace ns_Umbra_operator_add

// @f4 0x1428fbd20
namespace ns_Umbra_operator_div {
extern float real_3f800000;
struct Vector {
    float x;
    float y;
    float z;
};

// The vector divided by divisor.
Vector Umbra_operator_div(const Vector& vector, float divisor)
{
    float scale = real_3f800000 / divisor;
    Vector result;
    result.x = vector.x * scale;
    result.y = vector.y * scale;
    result.z = vector.z * scale;
    return result;
}
}   // namespace ns_Umbra_operator_div

// @f4 0x1428fbda0
namespace ns_Umbra_SIMDLoadW0 {
union Vector {
    float f[4];
    __m128 v;
};

// The direction (x, y, z, 0) as a vector.
__m128 Umbra_SIMDLoadW0(const float* direction)
{
    Vector result;
    result.f[0] = direction[0];
    result.f[1] = direction[1];
    result.f[2] = direction[2];
    result.f[3] = 0.0f;
    return result.v;
}
}   // namespace ns_Umbra_SIMDLoadW0

// @f4 0x142904e20
namespace ns_Umbra_mapArray {
struct Table
{
    uint8_t* base;
    uint32_t offset;
    int32_t stride;
};

uint8_t* Umbra_mapArray(void* object, const Table* table, int32_t index)
{
    uint8_t* start = (table->offset == 0) ? 0 : (table->base + table->offset);
    return start + table->stride * index;
}
}   // namespace ns_Umbra_mapArray

// @f4 0x142911980
namespace ns_Umbra_SIMDStore {
// Umbra (occlusion middleware) helper: stores an SSE vector into a 3-float vector. Name unknown (no PDB record).

void Umbra_SIMDStore(const __m128& src, float* dst)
{
    float raw[3] = { 0.0f, 0.0f, 0.0f };
    _mm_storeu_ps(raw, src);
    dst[0] = raw[0];
    dst[1] = raw[1];
    dst[2] = raw[2];
}
}   // namespace ns_Umbra_SIMDStore

// @f4 0x14291f1d0
namespace ns_Umbra_intersect_Umbra_AABB_Umbra_Sphere {
// src: UmbraAABB_ComputeOutcode symbol.
struct UmbraVec3
{
    float coordinates[3];

    UmbraVec3(float x, float y, float z)
    {
        coordinates[0] = x;
        coordinates[1] = y;
        coordinates[2] = z;
    }

    UmbraVec3 operator-(const UmbraVec3& other) const
    {
        return UmbraVec3(coordinates[0] - other.coordinates[0],
                         coordinates[1] - other.coordinates[1],
                         coordinates[2] - other.coordinates[2]);
    }

    float operator[](int axis) const
    {
        return coordinates[axis];
    }
};

// src: UmbraAABB_ComputeOutcode symbol.
struct UmbraAABB
{
    UmbraVec3 minimum;
    UmbraVec3 maximum;
};

// src: reasoned from the center and radius of the sphere.
struct UmbraSphere
{
    UmbraVec3 center;
    float radius;

    bool OverlapsDisplacementRange(const UmbraVec3& minDelta, const UmbraVec3& maxDelta,
                                   float& distanceSquared) const;
};

// src: reasoned from the sphere and axis-aligned box intersection test.
bool Umbra_intersect_Umbra_AABB_Umbra_Sphere(const UmbraAABB& box, const UmbraSphere& sphere)
{
    // Q14: Initialize the accumulator before constructing the two displacement vectors.
    float distanceSquared = 0.0f;
    const UmbraVec3 minDelta = sphere.center - box.minimum;
    const UmbraVec3 maxDelta = sphere.center - box.maximum;

    return sphere.OverlapsDisplacementRange(minDelta, maxDelta, distanceSquared);
}

// src: reasoned from the checks against the sphere radius in box-centered intervals.
inline bool UmbraSphere::OverlapsDisplacementRange(const UmbraVec3& minDelta, const UmbraVec3& maxDelta,
                                                   float& distanceSquared) const
{
    for (int axis = 0; axis < 3; ++axis) {
        if (minDelta[axis] < 0.0f) {
            if (minDelta[axis] < -radius)
                return false;
            distanceSquared += minDelta[axis] * minDelta[axis];
        } else if (maxDelta[axis] > 0.0f) {
            if (maxDelta[axis] > radius)
                return false;
            distanceSquared += maxDelta[axis] * maxDelta[axis];
        }
    }

    return distanceSquared <= radius * radius;
}
}   // namespace ns_Umbra_intersect_Umbra_AABB_Umbra_Sphere

// @f4 0x14291f2b0
namespace ns_Umbra_intersect_Umbra_Vector4_Umbra_Triangle {
namespace Umbra {

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Triangle
{
    Vector3 v[3];
};

}

static inline float dot(const Umbra::Vector4& p, const Umbra::Vector3& v)
{
    return p.x * v.x + p.y * v.y + p.z * v.z + p.w;
}

static inline uint32_t fsign(float f)
{
    return ~(*reinterpret_cast<uint32_t*>(&f) >> 31);
}

// src: PC_PDB_2019 0x14291f2b0
bool Umbra_intersect_Umbra_Vector4_Umbra_Triangle(const Umbra::Vector4& plane, const Umbra::Triangle& triangle)
{
    const Umbra::Vector3& v0 = triangle.v[0];
    const Umbra::Vector3& v1 = triangle.v[1];
    const Umbra::Vector3& v2 = triangle.v[2];
    float dist0 = dot(plane, v0);
    float dist1 = dot(plane, v1);
    if ((fsign(dist0) ^ fsign(dist1)) & 1)
        return true;
    float dist2 = dot(plane, v2);
    uint8_t s0 = static_cast<uint8_t>(fsign(dist0));
    uint8_t s2 = static_cast<uint8_t>(fsign(dist2));
    uint8_t result = static_cast<uint8_t>((s0 ^ s2) & 1);
    if (result)
        return true;
    return false;
}
}   // namespace ns_Umbra_intersect_Umbra_Vector4_Umbra_Triangle

// @f4 0x14291f3a0
namespace ns_Umbra_intersect_Umbra_Vector4_Umbra_AABB {
// Plane / AABB straddle test (Umbra-style math helpers).

inline uint32_t floatBitPattern(float f) { return *(uint32_t*)&f; }
inline uint32_t isPositiveBit(float f) { return ~(floatBitPattern(f) >> 31) & 1; }

struct Vector3 {
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
    float x, y, z;
};

struct Vector4 {
    float x, y, z, w;
};

struct AABB_14291f3a0 {
    Vector3 mn;
    Vector3 mx;
};

inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

bool Umbra_intersect_Umbra_Vector4_Umbra_AABB(const Vector4& plane, const AABB_14291f3a0& box)
{
    Vector3 vNegative;
    Vector3 vPositive;
    Vector3 n(plane.x, plane.y, plane.z);
    for (int i = 0; i < 3; i++) {
        if (!(floatBitPattern(n[i]) & 0x80000000)) {
            vNegative[i] = box.mn[i];
            vPositive[i] = box.mx[i];
        } else {
            vPositive[i] = box.mn[i];
            vNegative[i] = box.mx[i];
        }
    }
    float dNegative = dot(vNegative, n) + plane.w;
    float dPositive = dot(vPositive, n) + plane.w;
    return (isPositiveBit(dNegative) ^ isPositiveBit(dPositive)) != 0;
}
}   // namespace ns_Umbra_intersect_Umbra_Vector4_Umbra_AABB

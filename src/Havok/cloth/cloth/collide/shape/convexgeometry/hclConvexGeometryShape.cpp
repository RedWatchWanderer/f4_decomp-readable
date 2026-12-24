// Functions of Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f82920
namespace ns_hclConvexGeometryShape_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclConvexGeometryShape_vftable[];extern void* hkBaseObject_vftable[];
struct ArrayOwner{void* vtable;unsigned long long unk08,unk10;ArrayStorage first,second,third;void hclConvexGeometryShape_dtor();};
void ArrayOwner::hclConvexGeometryShape_dtor(){vtable=hclConvexGeometryShape_vftable;third.release(64);second.release(1);first.release(2);vtable=hkBaseObject_vftable;}
}   // namespace ns_hclConvexGeometryShape_dtor

// @f4 0x141f82a00
namespace ns_hclConvexGeometryShape_createConvexGeometry_hkStridedVertices_hkGeometry_bool {
extern "C" void hkgpConvexHull_ctor(void* self);
extern "C" void createConvexGeometry_hkgpConvexHull_hkStridedVertices_hkGeometry_bool(void* self, void* a, void* b, uint8_t c);
extern "C" void hkgpConvexHull_dtor(void* self);

extern "C" void hclConvexGeometryShape_createConvexGeometry_hkStridedVertices_hkGeometry_bool(void* a, void* b, uint8_t c)
{
    uint8_t buf[0x30];
    hkgpConvexHull_ctor(buf);
    createConvexGeometry_hkgpConvexHull_hkStridedVertices_hkGeometry_bool(buf, a, b, c);
    hkgpConvexHull_dtor(buf);
}
}   // namespace ns_hclConvexGeometryShape_createConvexGeometry_hkStridedVertices_hkGeometry_bool

// @f4 0x141f82a60
namespace ns_hclConvexGeometryShape_createConvexGeometry_hclConvexGeometryShape {
// Builds a temporary 0x30-byte object, fills it from a_source/a_arg (createConvexGeometry_hkgpConvexHull_hkStridedVertices_hkGeometry_bool), hands it to a_target
// (hkgpConvexHull_fetchPlanes) and destroys it.

struct Temp
{
	void hkgpConvexHull_ctor() throw();
	void hkgpConvexHull_dtor() throw();
	void createConvexGeometry_hkgpConvexHull_hkStridedVertices_hkGeometry_bool(void* a_source, void* a_arg, bool a_flag) throw();
	void hkgpConvexHull_fetchPlanes(void* a_target) throw();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
};

void hclConvexGeometryShape_createConvexGeometry_hclConvexGeometryShape(void* a_source, void* a_arg, void* a_target, bool a_flag)
{
	Temp temp;
	temp.hkgpConvexHull_ctor();
	temp.createConvexGeometry_hkgpConvexHull_hkStridedVertices_hkGeometry_bool(a_source, a_arg, a_flag);
	temp.hkgpConvexHull_fetchPlanes(a_target);
	temp.hkgpConvexHull_dtor();
}
}   // namespace ns_hclConvexGeometryShape_createConvexGeometry_hclConvexGeometryShape

// @f4 0x141f82d50
namespace ns_hclConvexGeometryShape_createTransformedShape {
struct Mat4
{
    __m128 r0, r1, r2, r3;
};

struct Out
{
    char pad[0x50];
    char sub[0x40];     // 0x50
    Mat4 m;   // 0x90
};

void hkString_memCpy(Out* out, void* src, uint32_t size) throw();
void hkTransformf_setInverse(void* dst, const Mat4* m) throw();

Out* hclConvexGeometryShape_createTransformedShape(void* src, const Mat4* m, Out* out)
{
    hkString_memCpy(out, src, 0x120);
    out->m = *m;
    hkTransformf_setInverse(out->sub, m);
    return out;
}
}   // namespace ns_hclConvexGeometryShape_createTransformedShape

// @f4 0x141f82dc0
namespace ns_hclConvexGeometryShape_getClosestPoint {
// A ray-clipping volume: the two traversal paths (grid and cell list) share
// its transform, bounds and cell storage. The grid side length sits at 0x110.
struct ClipVolume {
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
    uint16_t gridSide110;
};

void hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN(ClipVolume* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);
void hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne(ClipVolume* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out);

// Clips the ray against the volume, choosing the grid walk for volumes wider
// than one cell and the flat cell list otherwise.
void hclConvexGeometryShape_getClosestPoint(ClipVolume* volume, const float* origin, const float* extent,
                   int32_t unkR9, int64_t unkStack1, int64_t unkStack2, float* out) {
    if (volume->gridSide110 > 1) {
        hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN(volume, origin, extent, unkR9, unkStack1, unkStack2, out);
    } else {
        hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne(volume, origin, extent, unkR9, unkStack1, unkStack2, out);
    }
}
}   // namespace ns_hclConvexGeometryShape_getClosestPoint

// @f4 0x141f82e80
namespace ns_overlapBoxTetrahdron {
int hkcdIntersectAabbTriangle_hkAabb_hkVector4f_hkVector4f_hkVector4f(const __m128* point, const __m128* a, const __m128* b, const __m128* c);

// True when the point transformed by the matrix has no positive component.
inline bool IsTransformedNonPositive(const __m128* point, const __m128* matrix)
{
    __m128 v = *point;
    __m128 result = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), matrix[1]);
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), matrix[0]));
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), matrix[2]));
    result = _mm_add_ps(result, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xFF), matrix[3]));
    if (_mm_movemask_ps(_mm_cmple_ps(result, _mm_setzero_ps())) == 0xF)
        return true;
    return false;
}

// True when the point passes the triangle test against any face of the tetrahedron abcd, or, failing that, when the
// point transformed by the matrix has no positive component.
bool overlapBoxTetrahdron(const __m128* point, const __m128* a, const __m128* b, const __m128* c, const __m128* d,
                   const __m128* matrix)
{
    if (hkcdIntersectAabbTriangle_hkAabb_hkVector4f_hkVector4f_hkVector4f(point, a, b, c))
        return true;
    if (hkcdIntersectAabbTriangle_hkAabb_hkVector4f_hkVector4f_hkVector4f(point, b, c, d))
        return true;
    if (hkcdIntersectAabbTriangle_hkAabb_hkVector4f_hkVector4f_hkVector4f(point, c, d, a))
        return true;
    if (hkcdIntersectAabbTriangle_hkAabb_hkVector4f_hkVector4f_hkVector4f(point, a, b, d))
        return true;
    return IsTransformedNonPositive(point, matrix);
}
}   // namespace ns_overlapBoxTetrahdron

// @f4 0x141f82f60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_getPlaneEquation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf  hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

// src: PC_PDB_2019 0x141f82f60
void _getPlaneEquation(
    const hkVector4f* v0, const hkVector4f* v1, const hkVector4f* v2,
    const hkVector4f* inPoint, hkVector4f* planeEquation)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 second = _mm_sub_ps(v1->m_quad, v0->m_quad);
    __m128 first = _mm_sub_ps(v2->m_quad, v1->m_quad);

    __m128 shFirst = _mm_shuffle_ps(first, first, 0xc9);
    __m128 shSecond = _mm_shuffle_ps(second, second, 0xc9);
    __m128 c0 = _mm_mul_ps(shFirst, second);
    __m128 c1 = _mm_mul_ps(shSecond, first);
    __m128 cross = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);

    __m128 sq = _mm_mul_ps(cross, cross);
    __m128 s0 = _mm_shuffle_ps(sq, sq, 0);
    __m128 s1 = _mm_shuffle_ps(sq, sq, 0x55);
    __m128 s2 = _mm_shuffle_ps(sq, sq, 0xaa);
    __m128 len2 = _mm_add_ps(_mm_add_ps(s1, s0), s2);

    __m128 negLen = _mm_sub_ps(zero, len2);
    __m128 r = _mm_rsqrt_ps(len2);
    __m128 maskLE = _mm_cmple_ps(len2, zero);
    __m128 maskGT = _mm_cmplt_ps(negLen, zero);
    __m128 y = _mm_mul_ps(_mm_mul_ps(r, len2), r);
    __m128 scale = _mm_mul_ps(r, *(__m128*)hkMath_hkSse_floatHalf);
    __m128 refine = _mm_mul_ps(_mm_sub_ps(*(__m128*)hkMath_hkSse_floatThree, y), scale);

    __m128 normal = _mm_and_ps(_mm_mul_ps(_mm_andnot_ps(maskLE, refine), cross), maskGT);
    __m128 inv = _mm_andnot_ps(maskGT, cross);
    normal = _mm_or_ps(normal, inv);
    planeEquation->m_quad = normal;

    __m128 prod = _mm_mul_ps(v0->m_quad, normal);
    __m128 d0 = _mm_shuffle_ps(prod, prod, 0);
    __m128 d1 = _mm_shuffle_ps(prod, prod, 0x55);
    __m128 d2 = _mm_shuffle_ps(prod, prod, 0xaa);
    __m128 negDot = _mm_sub_ps(zero, _mm_add_ps(_mm_add_ps(d1, d0), d2));
    _mm_store_ss((float*)((char*)&planeEquation->m_quad + 12), negDot);

    // Apply the inPoint sign flip through the SDK helpers.
    hkSimdFloat32 dist = planeEquation->dot4xyz1(*inPoint);
    planeEquation->setFlipSign(*planeEquation, -dist);
}
}   // namespace ns_getPlaneEquation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

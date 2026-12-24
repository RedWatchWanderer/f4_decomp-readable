// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141803180
namespace ns_hkMath_quadAtan_hkGeometryProcessing {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatTwo;
extern const __m128 a1_hkGeometryProcessing;
extern const __m128 a0_hkGeometryProcessing;
extern const __m128 b1_hkGeometryProcessing;
extern const __m128 b0_hkGeometryProcessing;
extern const __m128 d1_hkGeometryProcessing;
extern const __m128 d0_hkGeometryProcessing;
extern const __m128 e1_hkGeometryProcessing;
extern const __m128 e0_hkGeometryProcessing;

namespace hkMath
{
	// src: PC_PDB_2019 0x141803180
	__m128 __cdecl quadAtan(const __m128& inX)
	{
		__m128 x = inX;

		__m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
		__m128 xabs = _mm_andnot_ps(hkMath_hkSse_signMask, x);

		const __m128 rb = _mm_rcp_ps(x);
		const __m128 rbr = _mm_mul_ps(x, rb);
		const __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
		__m128 inv_x = _mm_mul_ps(rb, d);
		inv_x = _mm_xor_ps(inv_x, hkMath_hkSse_signMask);

		__m128 select = _mm_cmpgt_ps(xabs, hkMath_hkSse_floatOne);

		sign = _mm_or_ps(sign, hkMath_hkSse_piOver2);
		__m128 bias = _mm_and_ps(sign, select);

		x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

		__m128 z = _mm_mul_ps(x, x);
		__m128 zm = _mm_mul_ps(z, x);
		bias = _mm_add_ps(bias, x);

		__m128 y = _mm_add_ps(_mm_mul_ps(z, a1_hkGeometryProcessing), a0_hkGeometryProcessing);
		__m128 z0 = _mm_add_ps(z, b1_hkGeometryProcessing);
		__m128 z1 = _mm_add_ps(z, d1_hkGeometryProcessing);
		__m128 z2 = _mm_add_ps(z, e1_hkGeometryProcessing);
		__m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0_hkGeometryProcessing);
		__m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0_hkGeometryProcessing);
		__m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0_hkGeometryProcessing);
		y = _mm_mul_ps(zm, y);
		y0 = _mm_mul_ps(y1, y0);
		y2 = _mm_mul_ps(y, y2);
		y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

		return y0;
	}
}
}   // namespace ns_hkMath_quadAtan_hkGeometryProcessing

// @f4 0x1418033f0
namespace ns_hkMath_quadSinCos_hkGeometryProcessing {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x1418033f0
void quadSinCos(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadSinCos_hkGeometryProcessing

// @f4 0x141803570
namespace ns_hkMath_quadAsin_hkGeometryProcessing {
// src: PC_PDB_2019 0x141803570 (hkMath::quadAsin, a copy inlined into hkGeometryProcessing.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hkGeometryProcessing;   // linearLimit
extern const __m128 coeff4_hkGeometryProcessing;   // coeff4
extern const __m128 coeff3_hkGeometryProcessing;   // coeff3
extern const __m128 coeff2_hkGeometryProcessing;   // coeff2
extern const __m128 coeff1_hkGeometryProcessing;   // coeff1
extern const __m128 coeff0_hkGeometryProcessing;   // coeff0

namespace hkMath
{
    __m128 quadAsin_141803570(__m128 xx);
}

__m128 hkMath::quadAsin_141803570(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hkGeometryProcessing);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hkGeometryProcessing, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkGeometryProcessing), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkGeometryProcessing), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkGeometryProcessing), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkGeometryProcessing), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hkGeometryProcessing

// @f4 0x141803670
namespace ns_hkMath_quadAcos_hkGeometryProcessing {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkGeometryProcessing;
extern "C" const __m128 coeff4_hkGeometryProcessing;
extern "C" const __m128 coeff3_hkGeometryProcessing;
extern "C" const __m128 coeff2_hkGeometryProcessing;
extern "C" const __m128 coeff1_hkGeometryProcessing;
extern "C" const __m128 coeff0_hkGeometryProcessing;

namespace hkMath {

// src: PC_PDB_2019 0x141803670
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkGeometryProcessing);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkGeometryProcessing);
    p = _mm_add_ps(p, coeff3_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkGeometryProcessing

// @f4 0x141803990
namespace ns_hkGeometryProcessing_SurfaceSampler_addGeometry {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern "C" hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

struct hkVector4f
{
    float m_quad[4];
};

struct hkGeometry
{
    char pad00[0x10];
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    int* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

namespace hkGeometryProcessing
{
    struct SurfaceSampler
    {
        struct Element
        {
            hkVector4f m_position;
            int m_index;
        };

        Element* m_elements;
        int m_elementCount;
        int m_elementCapacity;
        float m_domain;

        void addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);
        void addGeometry(const hkGeometry& geometry, int baseIndex);
    };
}

extern "C" void hkGeometryProcessing_SurfaceSampler_addElement(hkGeometryProcessing::SurfaceSampler* sampler, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);

// src: PC_PDB_2019 0x141803990
void hkGeometryProcessing::SurfaceSampler::addGeometry(const hkGeometry& geometry, int baseIndex)
{
    int required = m_elementCount + geometry.m_triangleCount;
    int capacity = m_elementCapacity & 0x3fffffff;
    if (capacity < required)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, required < doubled ? doubled : required, 8);
    }

    for (int i = 0; i < geometry.m_triangleCount; ++i)
    {
        int* triangle = geometry.m_triangles + i * 4;
        hkGeometryProcessing_SurfaceSampler_addElement(
            this,
            geometry.m_vertices[triangle[0]],
            geometry.m_vertices[triangle[1]],
            geometry.m_vertices[triangle[2]],
            i + baseIndex);
    }
}
}   // namespace ns_hkGeometryProcessing_SurfaceSampler_addGeometry

// @f4 0x141803f40
namespace ns_hkGeometryProcessing_squaredDistanceFromPointToLine_hkVector4f_hkVector4f_hkVector4f_hkSimdFloat32 {
struct hkGeometryProcessing
{
	static hkSimdFloat32 squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi);
};

// src: PC_PDB_2019 0x141803f40
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi)
{
	hkVector4f diff;
	diff.setSub(p0, p);
	hkVector4f dir;
	dir.setSub(p1, p0);
	hkSimdFloat32 ratio = diff.dot<3>(dir) / dir.lengthSquared<3>();
	hkSimdFloat32 zero;
	zero.setZero();
	toi = zero - ratio;
	toi.setClamped(toi, zero, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkVector4f closest;
	closest.setAddMul(diff, dir, toi);
	return closest.lengthSquared<3>();
}
}   // namespace ns_hkGeometryProcessing_squaredDistanceFromPointToLine_hkVector4f_hkVector4f_hkVector4f_hkSimdFloat32

// @f4 0x141806490
namespace ns_hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f {
extern const __m128 g_vectorfConstants_19_m128_f32_0;

__m128* hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f(__m128* result, const __m128* a, const __m128* b, const __m128* c)
{
    *result = _mm_mul_ps(_mm_add_ps(_mm_add_ps(*a, *b), *c), g_vectorfConstants_19_m128_f32_0);
    return result;
}
}   // namespace ns_hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f

// @f4 0x1418064b0
namespace ns_hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f_hkVector4f {
extern const __m128 g_vectorfConstants_20_m128_f32_0;

__m128* hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f_hkVector4f(__m128* result, const __m128* a, const __m128* b, const __m128* c, const __m128* d)
{
    __m128 sum = _mm_add_ps(*c, *d);
    __m128 total = _mm_add_ps(sum, _mm_add_ps(*a, *b));
    *result = _mm_mul_ps(total, g_vectorfConstants_20_m128_f32_0);
    return result;
}
}   // namespace ns_hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f_hkVector4f

// @f4 0x1418064e0
namespace ns_hkGeometryProcessing_weldVertices {
struct VisitorContext
{
    uint8_t data[0xa0];
};

extern uint8_t g_vectorfConstants_29_m128_f32_0;

void hkgpMesh_ctor(VisitorContext* context);
void hkgpMesh_appendFromGeometry_hkGeometry_hkTransformf_int_bool_bool(VisitorContext* context, void* target, uint8_t* filter,
                   int flags, uint8_t a, uint8_t b);
void hkGeometry_clear(void* target);
void hkgpMesh_appendToGeometry(VisitorContext* context, void* target, int mode);
void hkgpMesh_dtor(VisitorContext* context);

void hkGeometryProcessing_weldVertices(void* target)
{
    VisitorContext context;
    hkgpMesh_ctor(&context);
    hkgpMesh_appendFromGeometry_hkGeometry_hkTransformf_int_bool_bool(&context, target, &g_vectorfConstants_29_m128_f32_0, -1, 0, 0);
    hkGeometry_clear(target);
    hkgpMesh_appendToGeometry(&context, target, 0);
    hkgpMesh_dtor(&context);
}
}   // namespace ns_hkGeometryProcessing_weldVertices

// @f4 0x141806550
namespace ns_hkGeometryProcessing_isGeometryClosed {
struct Parser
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
    uint32_t unk78;
    uint32_t unk7c;
    uint64_t unk80;
    uint64_t unk88;
};

void hkgpIndexedMesh_ctor(Parser* parser, void* arg);
void hkgpIndexedMesh_appendFromGeometry(Parser* parser, void* arg);
void hkgpIndexedMesh_dtor(Parser* parser);

bool* hkGeometryProcessing_isGeometryClosed(bool* output, void* arg)
{
    Parser parser;
    hkgpIndexedMesh_ctor(&parser, arg);
    hkgpIndexedMesh_appendFromGeometry(&parser, arg);
    *output = (parser.unk78 == 0);
    hkgpIndexedMesh_dtor(&parser);
    return output;
}
}   // namespace ns_hkGeometryProcessing_isGeometryClosed

// @f4 0x1418065b0
namespace ns_hkGeometryProcessing_computeSurfaceArea {
extern __declspec(align(16)) const int hkMath_hkSse_floatHalf[4];
extern __declspec(align(16)) const int hkMath_hkSse_floatThree[4];
extern const float real_3f000000;

struct Vertex {
    __m128 position;
};

struct TriangleIndices {
    int first;
    int second;
    int third;
    int unk0c;
};

struct Mesh {
    uint64_t unk00;
    uint64_t unk08;
    Vertex* vertices;
    uint64_t unk18;
    TriangleIndices* indices;
    int32_t count;
};

struct hkGeometryProcessing {
    static float computeSurfaceArea(const Mesh& geometry);
};

// src: PC_PDB_2019 0x1418065b0
float hkGeometryProcessing::computeSurfaceArea(const Mesh& geometry)
{
    int64_t count = geometry.count;
    const Vertex* vertices = geometry.vertices;
    __m128 zero = _mm_setzero_ps();
    __m128 sum = zero;

    if (count > 0) {
        const TriangleIndices* triangle = geometry.indices;
        __m128 factor = *(__m128*)hkMath_hkSse_floatHalf;
        __m128 bias = *(__m128*)hkMath_hkSse_floatThree;

        do {
            __m128 v0 = vertices[triangle->first].position;
            __m128 edge0 = _mm_sub_ps(vertices[triangle->second].position, v0);
            __m128 edge1 = _mm_sub_ps(vertices[triangle->third].position, v0);
            ++triangle;

            __m128 term0 = _mm_mul_ps(_mm_shuffle_ps(edge1, edge1, 0xc9), edge0);
            __m128 term1 = _mm_mul_ps(_mm_shuffle_ps(edge0, edge0, 0xc9), edge1);
            __m128 cross = _mm_sub_ps(term0, term1);

            cross = _mm_shuffle_ps(cross, cross, 0xc9);
            cross = _mm_mul_ps(cross, cross);
            __m128 x = _mm_shuffle_ps(cross, cross, 0);
            __m128 y = _mm_shuffle_ps(cross, cross, 0x55);
            __m128 z = _mm_shuffle_ps(cross, cross, 0xaa);
            __m128 magnitudeSquared = _mm_add_ps(_mm_add_ps(y, x), z);

            __m128 inverse = _mm_rsqrt_ps(magnitudeSquared);
            __m128 mask = _mm_cmple_ps(magnitudeSquared, zero);
            __m128 approx = _mm_mul_ps(_mm_mul_ps(inverse, magnitudeSquared), inverse);
            __m128 scaled = _mm_mul_ps(inverse, factor);
            __m128 correction = _mm_sub_ps(bias, approx);
            __m128 length = _mm_mul_ps(_mm_mul_ps(correction, scaled), magnitudeSquared);
            sum = _mm_add_ps(sum, _mm_andnot_ps(mask, length));
        } while (--count != 0);
    }

    sum = _mm_mul_ss(sum, _mm_load_ss(&real_3f000000));
    return _mm_cvtss_f32(sum);
}
}   // namespace ns_hkGeometryProcessing_computeSurfaceArea

// @f4 0x141806b50
namespace ns_hkGeometryProcessing_generateClusters_hkGeometryProcessing_2 {
struct FloatArray {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getSize() const { return m_size; }
    __forceinline const float& operator[](int i) const { return m_data[i]; }
};

struct __declspec(align(16)) Vector4 {
    __m128 m_quad;

    __forceinline void setComponent0(const float& x) {
        m_quad = _mm_move_ss(m_quad, _mm_load_ss(&x));
    }
    __forceinline Vector4& operator=(const Vector4& v) {
        m_quad = v.m_quad;
        return *this;
    }
};

struct VectorArray {
    Vector4* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getCapacityAndFlags() const { return m_capacityAndFlags; }
    __forceinline Vector4& operator[](int i) { return m_data[i]; }
    __forceinline Vector4* begin() { return m_data; }
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern const __m128 g_vectorfConstants_2_m128_f32_0;

extern "C" void hkArrayUtil_reserve(void* result, unsigned char* alloc, void** data, int n, int elemSize);
extern "C" void hkGeometryProcessing_generateClusters(void* data, const void* weights, int numClusters, void* clusterIds, int maxIterations);

// src: PC_PDB_2019 0x141806b50
struct hkGeometryProcessing {
    static void generateClusters(const hkArray<float>& data,
                                 const hkArray<hkSimdFloat32>* weights,
                                 int numClusters,
                                 hkArray<int>& clusterIds,
                                 int maxIterations);
};

void hkGeometryProcessing::generateClusters(const hkArray<float>& data,
                                            const hkArray<hkSimdFloat32>* weights,
                                            int numClusters,
                                            hkArray<int>& clusterIds,
                                            int maxIterations)
{
    const FloatArray* src = reinterpret_cast<const FloatArray*>(&data);

    VectorArray vdata;
    vdata.m_data = 0;
    vdata.m_size = 0;
    vdata.m_capacityAndFlags = 0x80000000;

    int size = src->m_size;
    hkResult reserveResult;
    if (vdata.getCapacity() < size) {
        int cap2 = 2 * vdata.getCapacity();
        int newSize = (size < cap2) ? cap2 : size;
        hkArrayUtil_reserve(&reserveResult, hkContainerHeapAllocator_s_alloc, (void**)&vdata, newSize, 16);
    }

    Vector4 zero;
    zero.m_quad = g_vectorfConstants_2_m128_f32_0;
    Vector4* out = vdata.begin();
    int remaining = src->m_size - 1;
    vdata.m_size = size;
    if (remaining >= 0) {
        do {
            *out++ = zero;
        } while (--remaining >= 0);
    }

    for (int i = 0; i < src->m_size; ++i)
        vdata[i].setComponent0(src->m_data[i]);

    hkGeometryProcessing_generateClusters(&vdata, weights, numClusters, &clusterIds, maxIterations);

    int capacityAndFlags = vdata.getCapacityAndFlags();
    vdata.m_size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(vdata.begin(), vdata.getCapacity() * 16);
    }
}
}   // namespace ns_hkGeometryProcessing_generateClusters_hkGeometryProcessing_2

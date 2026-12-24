// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x141947120
namespace ns_hkMath_quadSinCos_hkgpMesh {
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

// src: PC_PDB_2019 0x141947120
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
}   // namespace ns_hkMath_quadSinCos_hkgpMesh

// @f4 0x1419472a0
namespace ns_hkMath_quadAsin_hkgpMesh {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hkgpMesh;
extern const __m128 coeff4_hkgpMesh;
extern const __m128 coeff3_hkgpMesh;
extern const __m128 coeff2_hkgpMesh;
extern const __m128 coeff1_hkgpMesh;
extern const __m128 coeff0_hkgpMesh;

// src: PC_PDB_2019 0x1419472a0
__m128 hkMath_quadAsin_hkgpMesh(const __m128& xx)
{
    __m128 signMask = hkMath_hkSse_signMask;
    __m128 value = xx;
    __m128 absValue = _mm_andnot_ps(signMask, value);
    __m128 sign = _mm_and_ps(value, signMask);

    __m128 clamped = _mm_min_ps(hkMath_hkSse_floatOne, absValue);
    __m128 smallMask = _mm_cmplt_ps(clamped, linearLimit_hkgpMesh);
    __m128 halfOneMinus = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, clamped), hkMath_hkSse_floatHalf);
    __m128 root = _mm_sqrt_ps(halfOneMinus);
    __m128 highMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, clamped);

    __m128 selX = _mm_or_ps(_mm_and_ps(root, highMask), _mm_andnot_ps(highMask, clamped));
    __m128 sq = _mm_mul_ps(clamped, clamped);
    __m128 selX2 = _mm_or_ps(_mm_and_ps(highMask, halfOneMinus), _mm_andnot_ps(highMask, sq));

    __m128 poly = coeff4_hkgpMesh;
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff3_hkgpMesh);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff2_hkgpMesh);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff1_hkgpMesh);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff0_hkgpMesh);
    poly = _mm_mul_ps(poly, selX2);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX), selX);

    __m128 highResult = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(poly, poly));
    __m128 selected = _mm_or_ps(_mm_and_ps(highResult, highMask), _mm_andnot_ps(highMask, poly));
    __m128 result = _mm_or_ps(_mm_andnot_ps(smallMask, selected), _mm_and_ps(smallMask, clamped));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hkgpMesh

// @f4 0x1419473a0
namespace ns_hkMath_quadAcos_hkgpMesh {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkgpMesh;
extern "C" const __m128 coeff4_hkgpMesh;
extern "C" const __m128 coeff3_hkgpMesh;
extern "C" const __m128 coeff2_hkgpMesh;
extern "C" const __m128 coeff1_hkgpMesh;
extern "C" const __m128 coeff0_hkgpMesh;

namespace hkMath {

// src: PC_PDB_2019 0x1419473a0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkgpMesh);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkgpMesh);
    p = _mm_add_ps(p, coeff3_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkgpMesh);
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
}   // namespace ns_hkMath_quadAcos_hkgpMesh

// @f4 0x141947950
namespace ns_hkgpMesh_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_3[];
extern unsigned char hkgpMesh_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkgpMesh_reset(Object*);
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_3(void*);
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_5(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void* hkgpMesh_dtor(Object* apArg1)
{
    apArg1->m0 = hkgpMesh_vftable;
    hkgpMesh_reset(apArg1);
    void* value7 = apArg1->m48;
    if (apArg1->m48 != 0)
    {
        Object2* value2 = apArg1->m48;
        int value3 = apArg1->m48->mc;
        apArg1->m48->m8 = 0;
        if (value3 >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value2->m0, (value3 & 0x3fffffff) * 0x40);
        }
        value2->m0 = 0;
        value2->mc = 0x80000000;
        Object4* result3 = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(value2, 0x28);
        value7 = value2;
    }
    int value8 = apArg1->m7c;
    apArg1->m78 = 0;
    if (value8 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m70, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m70 = 0;
    apArg1->m7c = 0x80000000;
    int value10 = (&apArg1->m6c)[0];
    apArg1->m68 = 0;
    if (value10 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m60, (value10 & 0x3fffffff) * 0x10);
    }
    apArg1->m60 = 0;
    apArg1->m6c = 0x80000000;
    int value12 = (&apArg1->m5c)[0];
    apArg1->m58 = 0;
    if (value12 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m50, (value12 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m0 = hkgpAbstractMesh_vftable_3;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&apArg1->m28);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_3(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_5(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkgpMesh_dtor

// @f4 0x141947ad0
namespace ns_hkgpMesh_reset {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m48; // +0x48
    uint8_t pad50[0x38];
    unsigned short m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkgpMesh_invalidateConvexHull(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(void*);

void hkgpMesh_reset(Object* apArg1)
{
    hkgpMesh_invalidateConvexHull(apArg1);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&apArg1->m28);
    Object2* value4 = apArg1->m48;
    int value5 = apArg1->m48->mc;
    apArg1->m48->m8 = 0;
    if (value5 >= 0)
    {
        ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value4->m0, (value5 & 0x3fffffff) * 0x40);
    }
    value4->m0 = 0;
    (&value4->mc)[0] = 0x80000000;
    value4->m10 = 0;
    value4->m20 = 0;
    value4->m18 = 0;
    apArg1->m88 = 0;
}
}   // namespace ns_hkgpMesh_reset

// @f4 0x141947b60
namespace ns_hkgpMesh_isClosedManifold {
struct hkgpMesh {
    struct Triangle {
        Triangle* m_next;
        uint8_t pad[0x20];
        uintptr_t m_links[3];
    };
    struct Edge {
        Triangle* m_t;
        int m_i;
        Edge(Triangle* t, int i) : m_t(t), m_i(i) {}
        bool isBound() const { return (m_t->m_links[m_i] & ~uintptr_t(3)) != 0; }
    };
    uint8_t pad0[0x30];
    Triangle* m_triangles;

    // src: PC_PDB_2019 0x141947b60
    bool isClosedManifold() const;
};

bool hkgpMesh::isClosedManifold() const {
    int i;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        for (i = 0; i < 3; ++i) {
            Edge e(t, i);
            if (!e.isBound()) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkgpMesh_isClosedManifold

// @f4 0x141947ba0
namespace ns_hkgpMesh_getBoundingBox {
struct hkVector4f
{
    __m128 m_quad;
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkgpMeshVertex
{
    hkgpMeshVertex* m_next;         // 0x00
    char pad08[0x18];
    hkVector4f m_position;          // 0x20
};

class hkgpMesh
{
public:
    hkAabb getBoundingBox() const;

    char pad00[0x18];
    hkgpMeshVertex* m_vertices;     // 0x18
};

// src: PC_PDB_2019 0x141947ba0
hkAabb hkgpMesh::getBoundingBox() const
{
    hkAabb aabb;
    __m128 first = m_vertices->m_position.m_quad;
    aabb.m_min.m_quad = first;
    aabb.m_max.m_quad = first;
    for (const hkgpMeshVertex* v = m_vertices; v; v = v->m_next)
    {
        aabb.m_min.setMin(aabb.m_min, v->m_position);
        aabb.m_max.setMax(aabb.m_max, v->m_position);
    }
    return aabb;
}
}   // namespace ns_hkgpMesh_getBoundingBox

// @f4 0x141947bf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpMesh_setPlane_hkVector4f_hkVector4f_hkVector4f_hkVector4f_bool {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkgpMesh : public hkReferencedObject {
    char m_vertices[24], m_triangles[24];
    void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<void*> m_planeRoots;
    void* m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength, m_epsMinTwiceTriangleArea;
public:
    void reportBadEdgeLength(const hkVector4f&, const hkVector4f&);
    bool setPlane(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkVector4f&, bool);
};
extern void hkgpMesh_reportBadAreaTriangle(hkgpMesh*, const hkVector4f&, const hkVector4f&, const hkVector4f&);

// src: PC_PDB_2019 0x141947bf0
bool hkgpMesh::setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& p, bool check)
{
    bool valid = true;
    const hkSimdFloat32 minLength = hkSimdFloat32::fromFloat(m_epsMinEdgeSqLength);
    hkVector4f ab;
    ab.setSub(b, a);
    if (check && !ab.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, b);
        valid = false;
    }
    hkVector4f ac;
    ac.setSub(c, a);
    if (check && !ac.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, c);
        valid = false;
    }
    hkVector4f bc;
    bc.setSub(c, b);
    if (check && !bc.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(c, b);
        valid = false;
    }
    p.setCross(ab, ac);
    p.setW(p.length<3>());
    if (check && !p.getComponent<3>().isGreaterEqual(hkSimdFloat32::fromFloat(m_epsMinTwiceTriangleArea))) {
        hkgpMesh_reportBadAreaTriangle(this, a, b, c);
        valid = false;
    }
    hkSimdFloat32 inverse;
    inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(p.getComponent<3>());
    p.mul(inverse);
    p.setW(-p.dot<3>(a));
    return valid;
}
}   // namespace ns_hkgpMesh_setPlane_hkVector4f_hkVector4f_hkVector4f_hkVector4f_bool
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141947e20
namespace ns_hkgpMesh_setPlane_hkgpMeshBase_Triangle_hkVector4f_bool {
struct Payload {
    uint64_t unk00;
    uint64_t unk08;
};

struct SubBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Payload payload;
};

struct DataHolder {
    uint64_t unk00;
    uint64_t unk08;
    SubBuffer* first;
    SubBuffer* second;
    SubBuffer* third;
};

void hkgpMesh_setPlane_hkVector4f_hkVector4f_hkVector4f_hkVector4f_bool(void* context, Payload* a, Payload* b, Payload* c, void* extra, bool flag);

void hkgpMesh_setPlane_hkgpMeshBase_Triangle_hkVector4f_bool(void* context, const DataHolder* holder, void* extra, bool flag)
{
    hkgpMesh_setPlane_hkVector4f_hkVector4f_hkVector4f_hkVector4f_bool(context, &holder->first->payload, &holder->second->payload, &holder->third->payload, extra, flag);
}
}   // namespace ns_hkgpMesh_setPlane_hkgpMeshBase_Triangle_hkVector4f_bool

// @f4 0x141947e60
namespace ns_hkgpMesh_updatePlane {
class hkVector4f { public: __m128 m_quad; };

struct hkgpMeshBase
{
    struct Vertex
    {
        char pad[0x20];
        hkVector4f m_position;
    };
    struct Triangle
    {
        char pad00[0x10];
        Vertex* m_vertices[3];
        char pad28[0x40 - 0x28];
        hkVector4f m_plane;
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
    bool setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& planeOut, bool normalize = true);
};

// src: PC_PDB_2019 0x141947e60
bool hkgpMesh::updatePlane(hkgpMeshBase::Triangle* triangle)
{
    hkVector4f newplane;
    if (setPlane(triangle->m_vertices[0]->m_position, triangle->m_vertices[1]->m_position, triangle->m_vertices[2]->m_position, newplane, true))
    {
        triangle->m_plane.m_quad = newplane.m_quad;
        return true;
    }
    return false;
}
}   // namespace ns_hkgpMesh_updatePlane

// @f4 0x141947ec0
namespace ns_hkgpMesh_fetchPositions {
// src: PC_PDB_2019 0x141947ec0
struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem); };

class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};

struct hkContainerHeapAllocator {};

template <class T, class A> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        const int oldSize = m_size;
        reserve(oldSize + n);
        m_size += n;
        return m_data + oldSize;
    }
};

struct Vertex
{
    Vertex* m_next;
    char pad08[0x18];
    hkVector4f m_position; // +0x20
};

class hkgpMesh
{
public:
    char pad[0x18];
    Vertex* m_vertexFirst;  // +0x18
    int m_numVertices;                // +0x20
    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

int hkgpMesh::fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* dst = positions.expandBy(m_numVertices);
    for (const Vertex* v = m_vertexFirst; v; v = v->m_next)
        *dst++ = v->m_position;
    return m_numVertices;
}
}   // namespace ns_hkgpMesh_fetchPositions

// @f4 0x141947f70
namespace ns_hkgpMesh_floodFillDetachedParts {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle {
    Triangle* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge {
    Triangle* m_triangle;
    int32_t m_index;

    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge link() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge next() const {
        return Edge(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge prev() const {
        return Edge(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct Mesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x141947f70
int32_t Mesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFillDetachedParts

// @f4 0x14195d0e0
namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh {
extern float real_358637bd;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void* hkgpMesh_TriangleShape_vftable[];

// src: RTTI
class hkMemoryAllocator;

void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Shape
{
    uint8_t unk00[0x40];
    float direction[4];
};

struct ShapeInfo
{
    uint8_t unk00[0x30];
    Shape* shape;
};

struct Leaf
{
    uint8_t unk00[0x20];
    ShapeInfo* shapeInfo;
};

struct ShapeArray
{
    Shape** data;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct ProjectionProvider
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(const float* axis, float* result) = 0;
};

struct CollideHandler
{
    virtual void unk00() = 0;
    virtual float unk08(void* context, const void* info, uint8_t flag) = 0;
};

struct Collider
{
    float aabbMin[4];
    CollideHandler* handler;
    ProjectionProvider* provider;
    ShapeArray* shapes;
    uint8_t flag28;
    uint8_t flag29;
};

struct Query
{
    Collider* collider;
    int32_t status;
};

struct TriangleInfo
{
    void** vtable;
    Shape* shape;
};

static inline __m128 Dot4(const float* direction, const __m128& result)
{
    __m128 dir = _mm_load_ps(direction);
    __m128 prod = _mm_mul_ps(dir, result);
    __m128 high = _mm_unpackhi_ps(prod, _mm_load_ps(direction));
    prod = _mm_shuffle_ps(prod, high, 0xc4);
    __m128 sum = _mm_shuffle_ps(prod, prod, 0x4e);
    sum = _mm_add_ps(sum, prod);
    __m128 paired = _mm_shuffle_ps(sum, sum, 0xb1);
    return _mm_add_ps(paired, sum);
}

// src: PC_PDB_2019 0x14195d0e0
void hkcdDynamicTree_Tree_processLeaf_hkgpMesh(void* tree, Query* query, Leaf* leaf)
{
    __m128 axisVec;
    __m128 negAxisVec;
    __m128 result;
    __m128 tolerance;
    __m128 negTolerance;
    TriangleInfo info;
    Collider* collider;
    Shape* shape;
    ProjectionProvider* provider;

    if (query->status == 0)
        goto setZero;

    collider = query->collider;
    shape = leaf->shapeInfo->shape;
    provider = (&collider->provider)[0];

    {
        __m128 dir = _mm_load_ps(shape->direction);
        _mm_store_si128((__m128i*)&axisVec, _mm_castps_si128(dir));
        __m128i bits = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 sign = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
        _mm_store_ps((float*)&negAxisVec, _mm_xor_ps(_mm_load_ps(shape->direction), sign));
    }

    {
        float epsilon;
        (&epsilon)[0] = real_358637bd;
        __m128 eps = _mm_load_ss(&epsilon);
        __m128 negAabb = _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(collider->aabbMin));
        tolerance = _mm_max_ps(_mm_shuffle_ps(eps, eps, 0), negAabb);
    }

    provider->unk10((float*)&axisVec, (float*)&result);
    if (_mm_ucomilt_ss(Dot4(shape->direction, result), tolerance))
        goto setOne;

    collider->provider->unk10((float*)&negAxisVec, (float*)&result);
    negTolerance = _mm_sub_ps(_mm_setzero_ps(), tolerance);
    if (_mm_ucomigt_ss(Dot4(shape->direction, result), negTolerance))
        goto setOne;

    {
        CollideHandler* handler = collider->handler;
        uint8_t flag = collider->flag29;
        void* context = (&collider->provider)[0];
        void** vtable = &hkgpMesh_TriangleShape_vftable[0];
        info.vtable = vtable;
        info.shape = shape;
        float distance = handler->unk08(context, &info, flag);
        __m128 broadcast = _mm_load_ss(&distance);
        broadcast = _mm_shuffle_ps(broadcast, broadcast, 0);
        if (_mm_ucomigt_ss(broadcast, *(const __m128*)collider->aabbMin))
            goto setOne;
    }

    collider->flag28 = 1;
    {
        ShapeArray* array = collider->shapes;
        if (array == 0)
            goto setZero;
        if ((uint32_t)array->count == (array->capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, array, 8);
        array->data[array->count] = shape;
        ++array->count;
    }
setOne:
    query->status = 1;
    return;
setZero:
    query->status = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh

// @f4 0x14195d2a0
namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    unsigned int m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mc; // +0xc
};

struct Object3
{
    char pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    char pad0[0x30];
    void* volatile m30; // +0x30
};

struct Object5
{
    void* m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, void*, int) throw();

void hkcdDynamicTree_Tree_processLeaf_hkgpMesh_2(void* apArg1, Object* apArg2, Object3* apArg3)
{
    if (apArg2->m8)
    {
        Object4* value5 = apArg3->m20;
        Object2* value4 = apArg2->m0;
        if (value4->m8 == (0x3fffffff & value4->mc))
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, value4, 8);
        }
        Object5* slot = (Object5*)((uint8_t*)value4->m0 + (__int64)value4->m8 * 8);
        slot->m0 = value5->m30;
        ++value4->m8;
        apArg2->m8 = 1;
        return;
    }
    apArg2->m8 = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh_2

// @f4 0x14195d320
namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh_3 {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct TriangleOverlap
{
    unsigned int m_result;
    unsigned int pad;
    hkVector4f m_tri[3];
};

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

struct Wrapper
{
    TriangleOverlap* m_base;
    unsigned int m_continue;
};

struct Tree
{
    void processLeaf(Wrapper& q, const NodeContext& leaf) const;
};

// src: PC_PDB_2019 0x14195d320
void Tree::processLeaf(Wrapper& q, const NodeContext& leaf) const
{
    if (q.m_continue)
    {
        const Triangle* t = leaf.m_node->tri;
        hkVector4f tri[3];
        tri[0] = t->v0->pos;
        tri[1] = t->v1->pos;
        tri[2] = t->v2->pos;
        TriangleOverlap* base = q.m_base;
        base->m_result |= hkcdIntersectTriangleTriangle(base->m_tri, tri);
        if (!base->m_result)
        {
            q.m_continue = 1;
            return;
        }
    }
    q.m_continue = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh_3

// @f4 0x14195d620
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_2 {
// Copies one value into each of n slots.
template <typename T>
inline void construct(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

// Growable array of leaf keys.
struct LeafArray
{
    hkUlong* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const hkUlong& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil_reserveMore(*reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc), this, sizeof(hkUlong));
        }
        construct(m_data + m_size, 1, t);
        m_size++;
    }
};

struct Collector
{
    LeafArray m_leaves;

    bool processLeaf(const hkUlong& leaf)
    {
        m_leaves.pushBack(leaf);
        return true;
    }
};

struct Node
{
    float m_aabb[8];
    hkUlong m_parent;
    hkUlong m_children[2];
};

struct Object
{
    void* m_storage[3];
    unsigned int m_numLeaves;
    unsigned int m_path;
    hkUlong m_root;
};

struct Stack;

struct Query
{
    Collector* m_collector;
    unsigned int m_continue;
    float m_aabb[8];
};

struct NodeContext
{
    float m_aabb[8];
    const Node* m_node;
    hkUlong m_index;
};

// Adds a leaf's key to the collector while the query has not been told to stop.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh(const Object& tree, Stack&, Query& query,
                   const NodeContext& context)
{
    query.m_continue = (query.m_continue && query.m_collector->processLeaf(context.m_node->m_children[1])) ? 1 : 0;
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_2

// @f4 0x14195d6a0
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_3 {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class hkcdDynamicTree_CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const hkcdDynamicTree_CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

// src: PDB 1.10.155
__declspec(align(16)) class TriangleOverlap
{
public:
	unsigned int m_found;
	char pad0[0xC];
	hkVector4f m_vertices[3];
};

// src: PDB 1.10.155
class AabbOverlapsWithEarlyExitWrapper
{
public:
	TriangleOverlap* m_query;
	unsigned int m_continue;
	char pad0[4];
	char m_aabb[0x20];
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,AabbOverlapsWithEarlyExitWrapper>
// src: PC_PDB_2019 0x14195d6a0
// Visits one leaf triangle and keeps searching while no triangle has been found yet.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_2(const void* tree, void* stack, AabbOverlapsWithEarlyExitWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	if (query->m_continue != 0)
	{
		TriangleOverlap* overlap = query->m_query;
		hkgpMeshBase_Triangle* triangle = context->m_node->m_children[1];
		hkVector4f triangleB[3];
		hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
		triangleB[0] = vertex->m_position;
		vertex = triangle->m_vertices[1];
		triangleB[1] = vertex->m_position;
		vertex = triangle->m_vertices[2];
		triangleB[2] = vertex->m_position;

		unsigned int hit = hkcdIntersectTriangleTriangle(overlap->m_vertices, triangleB);
		overlap->m_found |= hit;
		if (overlap->m_found == 0)
		{
			query->m_continue = 1;
			return;
		}
	}

	query->m_continue = 0;
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_3

// @f4 0x14195d720
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_4 {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

__declspec(align(16)) class hkSimdFloat32
{
public:
	__m128 m_real;
};

__declspec(align(16)) class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class hkcdDynamicTree_CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const hkcdDynamicTree_CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

__declspec(align(16)) class NearestFeaturePolicy
{
public:
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase_Triangle* m_nearestTriangle;
};

__declspec(align(16)) class ClosestFromPointWrapper
{
public:
	NearestFeaturePolicy* m_query;
	char pad0[8];
	hkVector4f m_point;
	hkSimdFloat32 m_distanceSquared;
	int m_selectResult;
};

extern "C" void hkGeometryProcessing_squaredDistanceFromPointToTriangle(hkSimdFloat32& result, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2, const hkVector4f& p3, hkVector4f& p4, hkVector4f* p5);

__declspec(align(16)) struct LeafFrame
{
	hkVector4f normal;
	hkVector4f coordinates;
	hkVector4f a;
	hkVector4f b;
	hkVector4f c;
};

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,ClosestFromPointWrapper> // src: PC_PDB_2019 0x14195d720
// Visits one leaf triangle and keeps it when it is closer than the current best.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_3(const void* tree, void* stack, ClosestFromPointWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	NearestFeaturePolicy* policy = query->m_query;
	hkgpMeshBase_Triangle* __restrict triangle = context->m_node->m_children[1];
	LeafFrame frame;
	hkSimdFloat32 distance;

	hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
	frame.a = vertex->m_position;
	vertex = triangle->m_vertices[1];
	frame.b = vertex->m_position;
	vertex = triangle->m_vertices[2];
	frame.c = vertex->m_position;

	hkGeometryProcessing_squaredDistanceFromPointToTriangle(distance, query->m_point, frame.a, frame.b, frame.c, frame.normal, &frame.coordinates);

	if (_mm_ucomilt_ss(distance.m_real, query->m_distanceSquared.m_real))
	{
		__m128 coordinates = frame.coordinates.m_quad;
		query->m_distanceSquared.m_real = distance.m_real;
		__m128 normal = frame.normal.m_quad;
		policy->m_nearestTriangle = triangle;
		policy->m_normal.m_quad = normal;
		policy->m_coordinates.m_quad = coordinates;
	}
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh_4

// @f4 0x14195d9a0
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh_2 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        hkArrayUtilC::construct(m_data + m_size, 1, t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct Node { uint8_t m_aabb[0x20]; uint64_t m_parent; uint64_t m_child; void* m_data; };   // data 30
    struct NodeContext { uint8_t m_aabb[0x20]; const Node* m_node; unsigned m_index; };          // node 20
};
}
namespace hkcdTreeQueriesStacks { struct Dynamic {}; }
namespace hkgpMeshInternals {
struct SimpleCollector {
    template <class NODE> bool processLeaf(const NODE* node) { m_hits.pushBack(node->m_data); return true; }
    hkArray<void*, hkContainerHeapAllocator> m_hits;
};
}
template <class STACK, int SIZE, int FLAGS>
class hkcdTreeQueries {
public:
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        template <class NODE> void processLeaf(const NODE& leaf);
        QUERY* m_query;     // 00
        int m_continue;     // 08
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> Wrap;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext DNodeCtx;

// src: PC_PDB_2019 0x14195d9a0
template <>
template <>
template <>
void Wrap::processLeaf<DNodeCtx>(const DNodeCtx& leaf) {
    m_continue = m_continue && m_query->processLeaf(leaf.m_node);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh_2

// @f4 0x14195da20
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh_3 {
// src: PC_PDB_2019 0x14195da20

class __declspec(align(16)) hkVector4f {
public:
    __m128 m_vec;
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&triangleA)[3], const hkVector4f (&triangleB)[3]);

struct VertexHolder {
    unsigned char m_padding[0x20];
    hkVector4f m_vertex;
};

struct ShapeVertexRefs {
    unsigned char m_padding[0x10];
    const VertexHolder* m_vertex0;
    const VertexHolder* m_vertex1;
    const VertexHolder* m_vertex2;
};

struct TreeNode {
    unsigned char m_padding[0x30];
    ShapeVertexRefs* m_shape;
};

struct NodeContext {
    unsigned char m_aabb[0x20];
    TreeNode* m_node;
};

struct OverlapContext {
    unsigned int m_result;
    unsigned char m_padding[12];
    hkVector4f m_triangle[3];
};

struct QueryWrapper {
    OverlapContext* m_overlap;
    unsigned int m_continue;
};

void hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh(QueryWrapper* self, const NodeContext& leaf)
{
    if (self->m_continue)
    {
        OverlapContext* overlap = self->m_overlap;
        ShapeVertexRefs* refs = leaf.m_node->m_shape;

        hkVector4f triangle[3];
        triangle[0] = refs->m_vertex0->m_vertex;
        triangle[1] = refs->m_vertex1->m_vertex;
        triangle[2] = refs->m_vertex2->m_vertex;

        const unsigned int result = hkcdIntersectTriangleTriangle(overlap->m_triangle, triangle);
        overlap->m_result |= result;
        if (overlap->m_result == 0)
        {
            self->m_continue = 1;
            return;
        }
    }
    self->m_continue = 0;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh_3

// @f4 0x14195db60
namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hkgpMesh {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_BinaryTrampoline_processLeaves_hkgpMesh(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,uint64_t * argument5,int64_t argument6,int64_t argument7)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*argument5;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(argument6 + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(argument7 + 0x20) + 0x30);
  return;
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hkgpMesh

// @f4 0x14195dbd0
namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_hkgpMesh {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_AllPairsWrapper_processLeaves_hkgpMesh(uint64_t *argument1,int64_t argument2,int64_t argument3)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*argument1;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(argument2 + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(argument3 + 0x20) + 0x30);
  return;
}
}   // namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_hkgpMesh

// @f4 0x14195dd90
namespace ns_hkAlgorithm_quickSort_hkgpMeshBase_Triangle_hkgpMesh_SortByArea {
class hkgpMeshBase {
public:
    struct Triangle;
};

class hkgpMesh {
public:
    struct SortByArea {};
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSortRecursive(T* pArr, int lb, int ub, Compare cmpLess);

template <class T, class Compare>
void quickSort(T* pArr, int iSize, Compare cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x14195dd90
template void hkAlgorithm::quickSort<hkgpMeshBase::Triangle*, hkgpMesh::SortByArea>(
    hkgpMeshBase::Triangle** pArr, int iSize, hkgpMesh::SortByArea cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hkgpMeshBase_Triangle_hkgpMesh_SortByArea

// @f4 0x14195ddb0
namespace ns_hkAlgorithm_quickSort_hkgpMesh_hkgpMeshInternals_CompareSetSize {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14195ddb0
void hkAlgorithm_quickSort_hkgpMesh_hkgpMeshInternals_CompareSetSize(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize(apData, 0, count - 1, less);
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpMesh_hkgpMeshInternals_CompareSetSize

// @f4 0x14195ddd0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkAlgorithm_quickSortRecursive_hkgpMeshBase_Triangle_hkgpMesh_SortByArea {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_originalPosition;
    hkVector4f m_position;
};

struct hkgpMeshBase::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];

    __forceinline hkSimdFloat32 twiceArea() const
    {
        const Vertex* origin = m_vertices[0];
        const Vertex* second = m_vertices[1];
        const Vertex* third = m_vertices[2];
        hkVector4f edgeA;
        hkVector4f edgeB;
        edgeA.setSub(second->m_position, origin->m_position);
        edgeB.setSub(third->m_position, origin->m_position);
        hkVector4f normal;
        normal.setCross(edgeA, edgeB);
        return normal.length<3>();
    }
};

class hkgpMesh : public hkgpMeshBase
{
public:
    struct SortByArea
    {
        __forceinline bool operator()(const Triangle* left, const Triangle* right) const
        {
            const hkSimdFloat32 rightArea = right->twiceArea();
            const hkSimdFloat32 leftArea = left->twiceArea();
            return leftArea.isGreater(rightArea) != 0;
        }
    };
};

namespace hkAlgorithm
{
// src: PC_PDB_2019 0x14195ddd0
template <typename T, typename Compare>
void quickSortRecursive(T* values, int first, int last, Compare compare)
{
sortPartition:
    {
        int right = last;
        const int middle = (first + last) >> 1;
        int left = first;
        const T pivot = values[middle];

        do
        {
            while (compare(values[left], pivot))
                ++left;
            while (compare(pivot, values[right]))
                --right;

            if (right < left)
                break;
            if (right != left)
                hkMath::swap(values[right], values[left]);
            --right;
            ++left;
        } while (left <= right);

        if (first < right)
            quickSortRecursive(values, first, right, compare);
        if (left >= last)
            return;
        first = left;
        goto sortPartition;
    }
}

template void quickSortRecursive(hkgpMeshBase::Triangle**, int, int, hkgpMesh::SortByArea);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpMeshBase_Triangle_hkgpMesh_SortByArea
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14196b010
namespace ns_hkArray_expandOne_hkgpMesh_4 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hkgpMesh_4(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hkgpMesh_4

// @f4 0x14196b060
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_expandOne {
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);
extern char hkContainerHeapAllocator_s_alloc;

struct Element
{
    char data[0x20];
};

struct Array
{
    Element* hkArray_hkAabb_hkContainerHeapAllocator_expandOne();

    Element* data;    // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

Element* Array::hkArray_hkAabb_hkContainerHeapAllocator_expandOne()
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x20);
    return &data[size++];
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_expandOne

// @f4 0x14196b120
namespace ns_hkGeometryProcessing_HashTable_find_hkgpMesh_2 {
struct HashKey {
    uint64_t low;
    uint64_t high;
};

struct HashItem {
    HashKey key;
    uint64_t value;
    uint64_t unk18;
};

struct HashBucket {
    HashItem* items;
    int32_t count;
    int32_t pad0c;
};

struct HashTable {
    HashItem* find(uint32_t hash, const HashKey& key);

    HashBucket* buckets;
    uint32_t bucketCount;
};

// Finds the item with the key.
HashItem* HashTable::find(uint32_t hash, const HashKey& key) {
    HashBucket& bucket = buckets[static_cast<int32_t>(hash % bucketCount)];
    int32_t found = -1;
    for (int32_t i = 0; i < bucket.count; ++i) {
        if (bucket.items[i].key.low == key.low && bucket.items[i].key.high == key.high) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        return 0;
    }
    return &bucket.items[found];
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpMesh_2

// @f4 0x14196b190
namespace ns_hkGeometryProcessing_HashTable_find_int_hkgpMesh_SingleEdge {
namespace hkgpMesh {

struct Vertex;

struct SingleEdge
{
    bool operator==(const SingleEdge& o) const
    {
        return (m_a == o.m_a && m_b == o.m_b) || (m_a == o.m_b && m_b == o.m_a);
    }

    const Vertex* m_a;
    const Vertex* m_b;
    char m_e[16];
    int m_refs;
    int pad;
};

}

struct EdgeArray
{
    int indexOf(const hkgpMesh::SingleEdge& t) const
    {
        for (int i = 0; i < m_size; i++)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    hkgpMesh::SingleEdge* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BucketArray
{
    EdgeArray* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing {

template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    BucketArray m_buckets;
    int m_numItems;
};

template <>
hkgpMesh::SingleEdge* HashTable<hkgpMesh::SingleEdge, void>::find(int hash, const hkgpMesh::SingleEdge& value)
{
    int b = (unsigned int)hash % (unsigned int)m_buckets.m_size;
    EdgeArray& bucket = m_buckets.m_data[b];
    int index = bucket.indexOf(value);
    if (index != -1)
        return &bucket.m_data[index];
    return 0;
}

}
}   // namespace ns_hkGeometryProcessing_HashTable_find_int_hkgpMesh_SingleEdge

// @f4 0x14196b220
namespace ns_hkGeometryProcessing_HashTable_find_hkgpMeshInternals_VertexPointer {
struct hkVector4f { __m128 m_quad; };
namespace hkgpMeshInternals { struct VertexPointer { const hkVector4f* m_vertex; void* m_data; }; }
struct VPArray { hkgpMeshInternals::VertexPointer* m_data; int m_size; int m_cap; };
struct VPArrayArray { VPArray* m_data; int m_size; int m_cap; };
static inline int indexOfVertex(const VPArray& arr, const hkVector4f& v)
{
    for (int i = 0; i < arr.m_size; i++)
    {
        if ((_mm_movemask_ps(_mm_cmpeq_ps(arr.m_data[i].m_vertex->m_quad, v.m_quad)) & 7) == 7)
            return i;
    }
    return -1;
}
namespace hkGeometryProcessing {
class HashTable
{
public:
    VPArrayArray m_buckets;
    int m_numItems;
    hkgpMeshInternals::VertexPointer* find(const hkgpMeshInternals::VertexPointer& value);
};
// src: PC_PDB_2019 0x14196b220
hkgpMeshInternals::VertexPointer* HashTable::find(const hkgpMeshInternals::VertexPointer& value)
{
    const hkVector4f& v = *value.m_vertex;
    float f[3];
    f[0] = ((const float*)&v)[0];
    f[1] = ((const float*)&v)[1];
    f[2] = ((const float*)&v)[2];
    unsigned int h = (*(unsigned int*)&f[0]) * 0x402e2f4bu ^ (*(unsigned int*)&f[1]) * 0x4037bad5u;
    h ^= (*(unsigned int*)&f[2]) * 0x728eebf3u;
    int bi = (int)(h % (unsigned int)m_buckets.m_size);
    VPArray& b = m_buckets.m_data[bi];
    int idx = indexOfVertex(b, v);
    return idx != -1 ? &b.m_data[idx] : 0;
}
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpMeshInternals_VertexPointer

// @f4 0x14196b2e0
namespace ns_hkGeometryProcessing_HashTable_find_int_hkgpMeshInternals_VertexPointer {
namespace hkgpMeshInternals {
struct VertexPointer {
	const hkVector4f* m_vertex;
	void* m_data;
};
}

namespace hkGeometryProcessing {
template <typename T, typename A>
class HashTable {
public:
	T* find(int hash, const T& value);
	hkArray<hkArray<T, A>, A> m_buckets;
	int m_numItems;
};

// src: PC_PDB_2019 0x14196b2e0
template <>
hkgpMeshInternals::VertexPointer*
HashTable<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>::find(int hash, const hkgpMeshInternals::VertexPointer& value)
{
	hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.getSize()];
	int index = -1;
	for (int i = 0; i < bucket.getSize(); i++) {
		if (bucket[i].m_vertex->equal(*value.m_vertex).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		return 0;
	}
	return &bucket[index];
}
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_int_hkgpMeshInternals_VertexPointer

// @f4 0x14196b820
namespace ns_hkgpTriangulatorType_flipEdge {
namespace hkGeometryProcessing
{
template <class Value, class Allocator>
struct HashTable;

template <class Value, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Block;
    Block* m_blocks;
};
}

// src: PC_PDB_2019
class hkgpTriangulatorBase
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <class Allocator>
    struct DefaultEdgeData;

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox;
        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;

        template <class Edge>
        Edge flipEdge(const Edge& edge) const;
    };
};

// src: reasoned names based on the directed triangle topology
namespace hkgpTopology
{
__forceinline int previousIndex(int index)
{
    return (0x12 >> (2 * index)) & 3;
}

__forceinline int nextIndex(int index)
{
    return (0x09 >> (2 * index)) & 3;
}

template <class Derived, class TriangulationVertex, class TriangulationTriangle, class VertexRef>
struct Edge
{
    TriangulationTriangle* m_triangle;
    int m_index;

    __forceinline Edge(TriangulationTriangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    __forceinline explicit Edge(uintptr_t packed)
    {
        m_index = static_cast<int>(packed) & 3;
        m_triangle = reinterpret_cast<TriangulationTriangle*>(packed & ~uintptr_t(3));
    }

    __forceinline Derived previous() const
    {
        const int index = previousIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived next() const
    {
        const int index = nextIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived link() const
    {
        return m_triangle->m_neighbors[m_index].getEdge();
    }

    // src: PC_PDB_2019 0x141973630
    __forceinline Derived master() const
    {
        const int index = m_index;
        const VertexRef destination = end();
        const VertexRef origin = start();
        TriangulationTriangle* const triangle = m_triangle;
        if (origin->compare(*destination) > 0)
        {
            const auto opposite = triangle->m_neighbors[index];
            if (opposite.isValid())
            {
                return opposite.getEdge();
            }
        }
        return Derived(triangle, index);
    }

    __forceinline VertexRef& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    __forceinline VertexRef& end() const
    {
        return m_triangle->m_vertices[nextIndex(m_index)];
    }

    __forceinline void bind(const Edge& opposite) const
    {
        m_triangle->m_neighbors[m_index].setEdge(static_cast<const Derived&>(opposite));
        if (opposite.m_triangle)
        {
            opposite.m_triangle->m_neighbors[opposite.m_index].setEdge(
                static_cast<const Derived&>(*this));
        }
    }

    // src: PC_PDB_2019 0x14196b370
    __forceinline Derived flip() const
    {
        const Derived opposite = link();
        const Derived previousEdge = previous();
        const Derived oppositePrevious = opposite.previous();
        start() = oppositePrevious.start();
        opposite.start() = previousEdge.start();

        opposite.bind(previousEdge.link());
        bind(oppositePrevious.link());
        previousEdge.bind(oppositePrevious);

        return previous();
    }
};
}

// src: PC_PDB_2019
template <class Allocator, class VertexData, class TriangleData, class EdgeData,
          class EdgePolicy, int VertexLimit, int VertexAlignment, int Options, int Mode>
class hkgpTriangulatorType
{
public:
    struct TriangulationVertex;
    struct TriangulationTriangle;

    struct Edge : hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*>
    {
        typedef hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*> Base;

        __forceinline Edge(TriangulationTriangle* triangle, int index) : Base(triangle, index)
        {
        }

        __forceinline explicit Edge(uintptr_t packed) : Base(packed)
        {
        }

        __forceinline int getAndClearConstraint() const
        {
            const Edge edge = this->master();
            const int bit = 1 << edge.m_index;
            const unsigned int mask = static_cast<unsigned int>(bit) & edge.m_triangle->m_constraints;
            edge.m_triangle->m_constraints &= ~mask;
            return static_cast<int>(mask);
        }

        __forceinline void setConstrained() const
        {
            const Edge edge = this->master();
            edge.m_triangle->m_constraints |= 1 << edge.m_index;
        }

        // src: PC_PDB_2019 0x14196b4a0
        __forceinline Edge flip() const
        {
            const int constrained = this->previous().getAndClearConstraint();
            const int oppositeConstrained = this->link().previous().getAndClearConstraint();
            const Edge edge = Base::flip();
            if (constrained)
            {
                edge.link().next().setConstrained();
            }
            if (oppositeConstrained)
            {
                edge.next().setConstrained();
            }
            return edge;
        }
    };

    struct EdgeLink
    {
        uintptr_t m_packedEdge;

        __forceinline bool isValid() const
        {
            return (m_packedEdge >> 2) != 0;
        }

        __forceinline Edge getEdge() const
        {
            return Edge(m_packedEdge);
        }

        __forceinline void setEdge(const Edge& edge)
        {
            m_packedEdge = reinterpret_cast<uintptr_t>(edge.m_triangle) +
                           static_cast<unsigned int>(edge.m_index);
        }
    };

    // src: reasoned names based on the planar coordinates and list links
    struct TriangulationVertex : VertexData
    {
        TriangulationVertex* m_next;
        TriangulationVertex* m_prev;
        int m_x;
        int m_y;

        __forceinline int compare(const TriangulationVertex& other) const
        {
            if (m_x < other.m_x)
            {
                return -1;
            }
            if (m_x > other.m_x)
            {
                return 1;
            }
            if (m_y < other.m_y)
            {
                return -1;
            }
            if (m_y > other.m_y)
            {
                return 1;
            }
            return 0;
        }

    };

    // src: reasoned names based on triangle connectivity and constraint flags
    struct TriangulationTriangle : TriangleData
    {
        TriangulationTriangle* m_next;
        TriangulationTriangle* m_prev;
        TriangulationVertex* m_vertices[3];
        EdgeLink m_neighbors[3];
        unsigned short m_tag;
        unsigned short m_constraints : 3;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> MeshEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<MeshEdgeData, hkContainerHeapAllocator> MeshEdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                            hkgpTriangulatorBase::TriangleBase, MeshEdgeData, MeshEdgePolicy,
                            -1, 4, 15, 0>::Edge MeshEdge;

struct MeshEdgePolicyShim
{
    MeshEdge hkgpTriangulatorType_flipEdge(const MeshEdge& edge) const;
};

// src: PC_PDB_2019 0x14196b820
MeshEdge MeshEdgePolicyShim::hkgpTriangulatorType_flipEdge(const MeshEdge& edge) const
{
    return edge.flip();
}
}   // namespace ns_hkgpTriangulatorType_flipEdge

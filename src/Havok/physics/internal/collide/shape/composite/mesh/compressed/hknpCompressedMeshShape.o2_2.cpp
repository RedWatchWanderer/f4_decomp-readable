// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSTArray.h"
#include <new>

// @f4 0x14157aee0
namespace ns_hkMath_quadCos_hknpCompressedMeshShape {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x14157aee0
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hknpCompressedMeshShape

// @f4 0x141593020
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_5 {
// src: PC_PDB_2019 0x141593020

extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkTransformf {
public:
    __m128 m_rot[3];
    __m128 m_translation;
};

class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

struct QueryCollector {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery {
    uint8_t unk00[0x128];
    QueryCollector* m_collector;
    hkTransformf m_transform;
    hkAabb m_queryAabb;

    static __forceinline __m128 aabbDistSqVec(const hkAabb& aabb, const hkAabb& queryAabb) {
        __m128 center = _mm_mul_ps(_mm_add_ps(queryAabb.m_min, queryAabb.m_max), g_vectorfConstants_18_m128_f32_0);
        __m128 halfExt = _mm_mul_ps(_mm_sub_ps(queryAabb.m_max, queryAabb.m_min), g_vectorfConstants_18_m128_f32_0);
        __m128 expMin = _mm_sub_ps(aabb.m_min, halfExt);
        __m128 expMax = _mm_add_ps(aabb.m_max, halfExt);
        __m128 clamped = _mm_min_ps(expMax, _mm_max_ps(expMin, center));
        __m128 diff = _mm_sub_ps(center, clamped);
        return _mm_mul_ps(diff, diff);
    }

    static __forceinline __m128 sum3(__m128 v) {
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 x = _mm_shuffle_ps(v, v, 0x00);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call(const SectionNodeContext* ctx) const;
};
uint32_t GetClosestPointsQuery::call(const SectionNodeContext* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_5

// @f4 0x141593190
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_6 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct TransformHolder {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder* tHolder;
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x141593190
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_6

// @f4 0x1415932b0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_7 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x1415932b0)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_7

// @f4 0x141593390
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_8 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x141593390
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_8

// @f4 0x1415934b0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_9 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x1415934b0)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_2(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_9

// @f4 0x141593a40
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141593a40
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape

// @f4 0x141593b20
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141593b20
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_2

// @f4 0x141593e00
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_3 {
// src: PC_PDB_2019 0x141593e00

extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkTransformf {
public:
    __m128 m_rot[3];
    __m128 m_translation;
};

class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

struct QueryCollector {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery {
    uint8_t unk00[0x128];
    QueryCollector* m_collector;
    hkTransformf m_transform;
    hkAabb m_queryAabb;

    static __forceinline __m128 aabbDistSqVec(const hkAabb& aabb, const hkAabb& queryAabb) {
        __m128 center = _mm_mul_ps(_mm_add_ps(queryAabb.m_min, queryAabb.m_max), g_vectorfConstants_18_m128_f32_0);
        __m128 halfExt = _mm_mul_ps(_mm_sub_ps(queryAabb.m_max, queryAabb.m_min), g_vectorfConstants_18_m128_f32_0);
        __m128 expMin = _mm_sub_ps(aabb.m_min, halfExt);
        __m128 expMax = _mm_add_ps(aabb.m_max, halfExt);
        __m128 clamped = _mm_min_ps(expMax, _mm_max_ps(expMin, center));
        __m128 diff = _mm_sub_ps(center, clamped);
        return _mm_mul_ps(diff, diff);
    }

    static __forceinline __m128 sum3(__m128 v) {
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 x = _mm_shuffle_ps(v, v, 0x00);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call(const SectionNodeContext* ctx) const;
};
uint32_t GetClosestPointsQuery::call(const SectionNodeContext* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_3

// @f4 0x141595240
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_15 {
// src: PC_PDB_2019 0x141595240

extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkTransformf {
public:
    __m128 m_rot[3];
    __m128 m_translation;
};

class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

struct QueryCollector {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery {
    uint8_t unk00[0x128];
    QueryCollector* m_collector;
    hkTransformf m_transform;
    hkAabb m_queryAabb;

    static __forceinline __m128 aabbDistSqVec(const hkAabb& aabb, const hkAabb& queryAabb) {
        __m128 center = _mm_mul_ps(_mm_add_ps(queryAabb.m_min, queryAabb.m_max), g_vectorfConstants_18_m128_f32_0);
        __m128 halfExt = _mm_mul_ps(_mm_sub_ps(queryAabb.m_max, queryAabb.m_min), g_vectorfConstants_18_m128_f32_0);
        __m128 expMin = _mm_sub_ps(aabb.m_min, halfExt);
        __m128 expMax = _mm_add_ps(aabb.m_max, halfExt);
        __m128 clamped = _mm_min_ps(expMax, _mm_max_ps(expMin, center));
        __m128 diff = _mm_sub_ps(center, clamped);
        return _mm_mul_ps(diff, diff);
    }

    static __forceinline __m128 sum3(__m128 v) {
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 x = _mm_shuffle_ps(v, v, 0x00);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call(const SectionNodeContext* ctx) const;
};
uint32_t GetClosestPointsQuery::call(const SectionNodeContext* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_15

// @f4 0x1415953b0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_16 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct TransformHolder {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder* tHolder;
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x1415953b0
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_16

// @f4 0x1415954d0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_17 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x1415954d0)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_3(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_17

// @f4 0x1415955b0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_18 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x1415955b0
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_18

// @f4 0x1415956d0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_19 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x1415956d0)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_4(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_19

// @f4 0x141595c60
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_4 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141595c60
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_4

// @f4 0x141595d40
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_5 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141595d40
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_5

// @f4 0x141596020
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_6 {
// src: PC_PDB_2019 0x141596020

extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkTransformf {
public:
    __m128 m_rot[3];
    __m128 m_translation;
};

class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

struct QueryCollector {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery {
    uint8_t unk00[0x128];
    QueryCollector* m_collector;
    hkTransformf m_transform;
    hkAabb m_queryAabb;

    static __forceinline __m128 aabbDistSqVec(const hkAabb& aabb, const hkAabb& queryAabb) {
        __m128 center = _mm_mul_ps(_mm_add_ps(queryAabb.m_min, queryAabb.m_max), g_vectorfConstants_18_m128_f32_0);
        __m128 halfExt = _mm_mul_ps(_mm_sub_ps(queryAabb.m_max, queryAabb.m_min), g_vectorfConstants_18_m128_f32_0);
        __m128 expMin = _mm_sub_ps(aabb.m_min, halfExt);
        __m128 expMax = _mm_add_ps(aabb.m_max, halfExt);
        __m128 clamped = _mm_min_ps(expMax, _mm_max_ps(expMin, center));
        __m128 diff = _mm_sub_ps(center, clamped);
        return _mm_mul_ps(diff, diff);
    }

    static __forceinline __m128 sum3(__m128 v) {
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 x = _mm_shuffle_ps(v, v, 0x00);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call(const SectionNodeContext* ctx) const;
};
uint32_t GetClosestPointsQuery::call(const SectionNodeContext* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpCompressedMeshShape_6

// @f4 0x1415962f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_8 {
// src: PC_PDB_2019 0x1415962f0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
            const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
            const int result = hit0 | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperUnscaled, hknpCompressedMeshShapeTree>::Member::call<hknpCompressedMeshShapeTree::NodeContext>(
    AabbCastWrapperUnscaled& q, const hknpCompressedMeshShapeTree::NodeContext* c)
{
    return q.processChildren<hknpCompressedMeshShapeTree>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415964f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_9 {
// src: PC_PDB_2019 0x1415964f0
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0xd0) is read here.
    template <int FLAGS>
    struct RayCastQuery
    {
        hkUint8 m_pad0[0xd0];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
            hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(exit0);
            const bool hit1 = entry1.isLessEqual(exit1);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > RayCastWrapperCms;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperCms, hknpCompressedMeshShapeTree>::Member::call<hknpCompressedMeshShapeTree::NodeContext>(
    RayCastWrapperCms& q, const hknpCompressedMeshShapeTree::NodeContext* c)
{
    return q.processChildren<hknpCompressedMeshShapeTree>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141596610
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_10 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct TransformHolder {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder* tHolder;
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x141596610
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_10

// @f4 0x141596730
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_11 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141596730)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_3(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_11

// @f4 0x141596810
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_12 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x141596810
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_12

// @f4 0x141596930
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141596930)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_4(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_13

// @f4 0x1415e4110
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_enterSubTree {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct ShapeCastQueryBase : BaseUnaryQuery {
    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e4110
uint32_t hknpCompressedMeshShapeInternals::ShapeCastQueryBase::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
{
    if (m_mask) {
        int bit = ctx.m_index;

        const long long wordBase = m_mask->m_owner->m_storage->m_wordBase << 3;

        if (!((m_mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return 0;
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    const int32_t index = static_cast<int32_t>(to - tree->m_sections.m_data);
    if (index != m_sectionIndex || m_lastIndex != index) {
        m_section = tree->m_sections.m_data + index;
        m_lastIndex = index;
        m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = m_section;
        m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
        m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        m_numShared = sec->m_sharedVertices & 0xff;
        m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
        m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
        const uint16_t* indices = m_sharedIndices;
        m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
    }
    return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_enterSubTree

// @f4 0x1415e46d0
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_expandBy {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1415e46d0
template <>
unsigned char* hkArray<unsigned char, hkContainerHeapAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(unsigned char)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_expandBy

// @f4 0x1415e4740
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandBy {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    T* expandBy(int n) { return this->_expandBy(Allocator::get(), n); }
};

// src: PC_PDB_2019 0x1415e4740
template unsigned int* hkArray<unsigned int, hkContainerHeapAllocator>::expandBy(int);
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandBy

// @f4 0x1415e47b0
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    unsigned long long *data; int size; int capacityAndFlags;
    unsigned long long *hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy(int n);
};
unsigned long long *hkArrayStub::hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    unsigned long long *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy

// @f4 0x1415e4820
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandOne {
struct IntArray_1415e4820
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_1415e4820* array, uint32_t allocatorTag);

int32_t* hkArray_unsigned_int_hkContainerHeapAllocator_expandOne(IntArray_1415e4820* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandOne

// @f4 0x1415e4870
namespace ns_hkArray_expandOne_hknpCompressedMeshShape {
struct Entry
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
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

Entry* hkArray_expandOne_hknpCompressedMeshShape(EntryArray* array)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape

// @f4 0x1415e48c0
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_2 {
namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class FirstTree, class SecondTree>
    struct SlotPair;
};
struct hknpCompressedMeshShapeTree;

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1415e48c0
template <>
hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>&
hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 96;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, elementSize);
    char* data = reinterpret_cast<char*>(m_data);
    const __int64 index = m_size;
    auto* element = reinterpret_cast<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>*>(data + index * elementSize);
    ++m_size;
    return *element;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_2

// @f4 0x1415e4910
namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_expandOne {
struct IntArray_1415e4820;

struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, IntArray_1415e4820*, uint32_t);

uint64_t* hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, reinterpret_cast<IntArray_1415e4820*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_expandOne

// @f4 0x1415e4960
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandOne {
struct IntArray_1415e4820;

struct Object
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
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_1415e4820*,uint32_t);

Object* hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_1415e4820*)array, 0x70);

    Object* entry = array->data + array->size;
    ++array->size;
    return entry;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandOne

// @f4 0x1415e49b0
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_3 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hknpCompressedMeshShape_2(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_3

// @f4 0x1415e4a00
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_4 {
struct IntArray_1415e4820;

struct IntArray_1415e4a00
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_1415e4820*,uint32_t);

int32_t* hkArray_expandOne_hknpCompressedMeshShape_3(IntArray_1415e4a00* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_1415e4820*)array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_4

// @f4 0x1415e4a50
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_5 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12
{
    float v[3];
};

struct Array
{
    Elem12* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

Elem12* hkArray_expandOne_hknpCompressedMeshShape_4(Array* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Elem12));
    return &array->m_data[array->m_size++];
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_5

// @f4 0x1415e4aa0
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_6 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hknpCompressedMeshShape_5(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_6

// @f4 0x1415e4af0
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_7 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hknpCompressedMeshShape_6(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_7

// @f4 0x1415e4b40
namespace ns_hkArray_expandOne_hknpCompressedMeshShape_8 {
struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

int32_t* hkArray_expandOne_hknpCompressedMeshShape_7(IntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShape_8

// @f4 0x1415e4b90
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandOne {
struct IntArray_1415e4820;

struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_1415e4820*,uint32_t);

uint64_t* hkArray_unsigned_int64_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_1415e4820*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandOne

// @f4 0x1415e4cb0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_fetchChildren {
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128i hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
struct Codec3Axis4
{
    hkUint32 m_packed;

    int getRightChildOffset() const { return reinterpret_cast<const hkUint8*>(&m_packed)[3] & 0xfe; }

    static void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right,
                       hkAabb& leftBounds, hkAabb& rightBounds);
};

class DynamicStorage4
{
protected:
    hkArray<Codec3Axis4> m_nodes;
    hkAabb m_domain;
};

template <class Storage>
class Tree : public Storage
{
public:
    struct NodeContext
    {
        hkAabb m_aabb;
        int m_index;
        __declspec(align(16)) const Codec3Axis4* m_node;
    };

    void fetchChildren(const NodeContext& parent, NodeContext* children, bool useParentBounds) const;
};

inline void Codec3Axis4::unpack(const hkAabb& parent, const Codec3Axis4& leftNode, const Codec3Axis4& rightNode,
                              hkAabb& leftBounds, hkAabb& rightBounds)
{
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    hkIntVector leftAxes, rightAxes;
    leftAxes.loadNotAligned<1>(&leftNode.m_packed);
    leftAxes.setSplit8To32(leftAxes);
    rightAxes.loadNotAligned<1>(&rightNode.m_packed);
    rightAxes.setSplit8To32(rightAxes);

    hkIntVector nibbleMask;
    nibbleMask.m_quad = hkcdStaticTree_Codec3Axis_v_mask;
    hkIntVector highNibbles, lowNibbles;
    hkVector4f leftLower, leftUpper, rightLower, rightUpper;

    highNibbles.setShiftRight32<4>(leftAxes);
    lowNibbles.setAnd(leftAxes, nibbleMask);
    highNibbles.convertS32ToF32(leftLower);
    lowNibbles.convertS32ToF32(leftUpper);
    leftLower.mul(leftLower);
    leftUpper.mul(leftUpper);
    leftLower.mul(scale);
    leftUpper.mul(scale);

    highNibbles.setShiftRight32<4>(rightAxes);
    lowNibbles.setAnd(rightAxes, nibbleMask);
    highNibbles.convertS32ToF32(rightLower);
    lowNibbles.convertS32ToF32(rightUpper);
    rightLower.mul(rightLower);
    rightUpper.mul(rightUpper);
    rightLower.mul(scale);
    rightUpper.mul(scale);

    leftBounds.m_min.setAdd(parent.m_min, leftLower);
    leftBounds.m_max.setSub(parent.m_max, leftUpper);
    rightBounds.m_min.setAdd(parent.m_min, rightLower);
    rightBounds.m_max.setSub(parent.m_max, rightUpper);
}

// src: PC_PDB_2019 0x1415e4cb0
template <>
void Tree<DynamicStorage4>::fetchChildren(const NodeContext& parent, NodeContext* children, bool) const
{
    children[0].m_index = parent.m_index + 1;
    children[1].m_index = parent.m_node->getRightChildOffset() + parent.m_index;
    children[0].m_node = &m_nodes[children[0].m_index];
    children[1].m_node = &m_nodes[children[1].m_index];
    Codec3Axis4::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_fetchChildren
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415e4db0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_fetchChildren {
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::fetchChildren(const NodeContext&, NodeContext*, bool) const
// src: PC_PDB_2019 0x1415e4db0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage5, Codec3Axis, Codec3Axis5, Slot and NodeContext: their members and
//      layouts; the unpack and getDelta bodies are read from the game's code, no header of them is shipped)

// v_mask (Codec3Axis::v_mask, the 4-bit mask) has no name in the symbol map: its address is the placeholder below.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: m_xyz, the static unpack)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        /// the children's boxes: A takes the high nibbles of its three bytes, B the same of its own; the squared nibble
        /// scales the parent's extent
        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4 extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);

            hkVector4 minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint8 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 8) | m_loData; }
    };

    struct DynamicStorage5Base
    {
        const Codec3Axis5* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage5 : public DynamicStorage5Base
    {
    };

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

        hkAabb m_domain;
    };
}

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
    children[0].m_node = getNode(children[0].m_index, useCache);
    children[1].m_node = getNode(children[1].m_index, useCache);
    hkcdStaticTree::Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_fetchChildren

// @f4 0x1415e4eb0
namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_filterPrimitiveKey {
struct Object
{
    uint8_t unknown000[0x90];
    uint32_t unknown090;
};

struct Target
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual bool unknown020(uint32_t value) = 0;
};

bool hknpCompressedMeshShapeInternals_BaseUnaryQuery_filterPrimitiveKey(Object* object, Target* target, uint32_t value)
{
    return target == NULL || target->unknown020(value << object->unknown090);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_filterPrimitiveKey

// @f4 0x1415e4ef0
namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInA {
struct Checker {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20(uint32_t value) = 0;
};

struct Object {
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
    uint32_t shift;
};

bool hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInA(const Object* config, Checker* checker, uint32_t value)
{
    if (checker == 0 || checker->unk20(value << config->shift))
        return true;
    return false;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInA

// @f4 0x1415e4f30
namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInB {
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

struct hknpShapeKeyMask : public hkBaseObject
{
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isShapeKeyEnabled(uint32_t key) const;     // slot 4
};

namespace hknpCompressedMeshShapeInternals
{
    struct BaseBinaryQuery
    {
        bool filterPrimitiveKeyInB(const hknpShapeKeyMask* mask, unsigned int key) const;

        char pad00[0x124];
        int m_bitsShiftB;       // 0x124
    };
}

// src: PC_PDB_2019 0x1415e4f30
bool hknpCompressedMeshShapeInternals::BaseBinaryQuery::filterPrimitiveKeyInB(const hknpShapeKeyMask* mask, unsigned int key) const
{
    if (mask && !mask->isShapeKeyEnabled(key << m_bitsShiftB))
        return false;
    return true;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInB

// @f4 0x1415e4f90
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue {
struct RecordArray
{
    uint8_t* data;
    int count;
};

int hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue(const RecordArray* array, uint32_t value)
{
    int64_t count = array->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        const uint8_t* record = array->data + 3;
        do {
            uint8_t flags = *record;
            if ((flags & 1) == 0 && value == (flags >> 1))
                return index;
            ++i;
            ++index;
            record += 4;
        } while (i < count);
    }
    return -1;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue

// @f4 0x1415e4fd0
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_get {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    bool operator==(hkResultEnum e) const { return m_enum == e; }
    hkResultEnum m_enum;
};

class hkContainerHeapAllocator {};
template <typename K> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    hkResult get(K key, V* out) const;

    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K, typename V, typename Ops, typename A>
class hkMap : public hkMapBase<K, V, Ops>
{
};

template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    hkResult get(K key, V* out) const;

    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, A> m_map;
};

// src: PC_PDB_2019 0x1415e4fd0
template <>
hkResult hkPointerMap<int, int, hkContainerHeapAllocator>::get(int key, int* out) const
{
    unsigned __int64 tmp;
    if (m_map.get((unsigned __int64)(__int64)key, &tmp) == HK_SUCCESS)
    {
        *out = (int)tmp;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_get

// @f4 0x141600b00
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x141600b00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct SlotPair
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141600b00
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair, hkContainerHeapAllocator>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape

// @f4 0x141600b50
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x141600b50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct SlotPair
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141600b50
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair, hkContainerHeapAllocator>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_2

// @f4 0x141600ba0
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_3 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_3

// @f4 0x141600bf0
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_4 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_2(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShape_4

// @f4 0x141600c40
namespace ns_hkArray_pushBack_hknpCompressedMeshShape {
// Append an element to a hkArray, growing the storage first when the element count has
// reached the stored capacity. The capacity lives in the low 30 bits of the capacity-and-flags
// word; the element size is handed to the growth helper so it can allocate the right block.
// src: PC_PDB_2019 0x141600c40

class hkMemoryAllocator {
public:
    void* vtbl;
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& arAllocator, void* pArray, int iElementSize);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator {
public:
    void* vtbl;
};

template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BuildEdge {
    unsigned int m_packed;
    unsigned int m_data;
    unsigned int m_extra;
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

extern "C" void hkArray_pushBack_hknpCompressedMeshShape(hkArray<BuildEdge, hkContainerHeapAllocator>* pArray, const BuildEdge& arEdge) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, pArray, 12);
    }

    BuildEdge* pDest = &pArray->m_data[pArray->m_size];
    if (pDest) {
        *pDest = arEdge;
    }
    pArray->m_size++;
}
}   // namespace ns_hkArray_pushBack_hknpCompressedMeshShape

// @f4 0x141600cb0
namespace ns_hkArray_pushBack_hknpCompressedMeshShape_2 {
extern "C" {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void* alloc, void** data, int elemSize);
}

// Havok vector and bounds types  // src: PDB 1.10.155
struct hkVector4f
{
    __m128 m_quad;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator
{
};

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr
    {
    };

    template <typename T>
    struct Tree
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const void* m_node;
            unsigned __int64 m_index;
        };
    };
}

template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext NodeContextT;

// hkArray<NodeContext, hkContainerHeapAllocator>::pushBack  // src: PC_PDB_2019 0x141600cb0
void hkArray<NodeContextT, hkContainerHeapAllocator>::pushBack(const NodeContextT& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (void**)&m_data, 48);

    NodeContextT* slot = &m_data[m_size];
    slot->m_aabb = e.m_aabb;
    slot->m_node = e.m_node;
    slot->m_index = e.m_index;
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hknpCompressedMeshShape_2

// @f4 0x141600d20
namespace ns_hkArray_pushBack_hknpCompressedMeshShape_3 {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, int32_t itemSize);

void hkArray_pushBack_hknpCompressedMeshShape_2(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x18);

    Object* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
    }
    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hknpCompressedMeshShape_3

// @f4 0x141600d90
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;
class hkContainerTempAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141600d90
template <>
void hkArray<hkVector4f, hkContainerHeapAllocator>::pushBack(const hkVector4f& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkVector4f));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_quad);
    ++m_size;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_pushBack

// @f4 0x141600ea0
namespace ns_hkcdSimdTreeUtils_rayCastFourAabbs {
struct hkcdRay;
namespace hkcdSimdTree {
struct TransposedPoint { hkVector4f m_x, m_y, m_z; };
}
struct hkcdFourAabb { hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz; };

namespace hkcdSimdTreeUtils {
// src: PC_PDB_2019 0x141600ea0
hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT,
    const hkcdSimdTree::TransposedPoint& invDirT, const hkVector4f& fractionsIn,
    const hkcdFourAabb* node, hkVector4f* __restrict fractionsOut)
{
    hkVector4f lx, hx, ly, hy, lz, hz;
    lx.setSub(node->m_lx, orgT.m_x);
    hx.setSub(node->m_hx, orgT.m_x);
    ly.setSub(node->m_ly, orgT.m_y);
    hy.setSub(node->m_hy, orgT.m_y);
    lz.setSub(node->m_lz, orgT.m_z);
    hz.setSub(node->m_hz, orgT.m_z);

    hkVector4f nearXt, farXt, nearYt, farYt, nearZt, farZt;
    nearXt.setMul(lx, invDirT.m_x);
    farXt.setMul(hx, invDirT.m_x);
    nearYt.setMul(ly, invDirT.m_y);
    farYt.setMul(hy, invDirT.m_y);
    nearZt.setMul(lz, invDirT.m_z);
    farZt.setMul(hz, invDirT.m_z);

    hkVector4f nearX, farX, nearY, farY, nearZ, farZ;
    nearX.setMin(nearXt, farXt);
    farX.setMax(nearXt, farXt);
    nearY.setMin(nearYt, farYt);
    farY.setMax(nearYt, farYt);
    nearZ.setMin(nearZt, farZt);
    farZ.setMax(nearZt, farZt);

    hkVector4f nearMax, farMin;
    nearMax.setMax(nearX, nearY);
    farMin.setMin(farX, farY);
    nearMax.setMax(nearMax, nearZ);
    farMin.setMin(farMin, farZ);
    farMin.setMin(farMin, fractionsIn);
    nearMax.setMax(nearMax, hkVector4f::getZero());
    hkVector4fComparison result;
    result.setAnd(nearMax.lessEqual(farMin), node->m_lx.lessEqual(node->m_hx));
    *fractionsOut = nearMax;
    return result;
}
}
}   // namespace ns_hkcdSimdTreeUtils_rayCastFourAabbs
